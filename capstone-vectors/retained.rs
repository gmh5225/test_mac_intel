use iced_x86::{Decoder, DecoderOptions, FastFormatter, Formatter, Instruction, InstructionInfoFactory, IntelFormatter, OpAccess, UsedMemory, UsedRegister};
use std::hint::black_box;

#[repr(C)]
pub struct Counts {
    accepted: u64, rejected: u64, decoded_bytes: u64, skipped_bytes: u64,
    boundaries: u64, fields: u64, values: u64,
    batches:u64, max_records:u64, live_output_bytes:u64,
}
impl Counts {
    fn boundary(&mut self, ip: u64, bytes: usize, valid: bool) {
        self.boundaries = (self.boundaries ^ ip).wrapping_mul(1099511628211);
        self.boundaries = (self.boundaries ^ (2*bytes as u64 + u64::from(valid))).wrapping_mul(1099511628211);
        if valid { self.accepted+=1; self.decoded_bytes+=bytes as u64; }
        else { self.rejected+=1; self.skipped_bytes+=bytes as u64; }
    }
}
struct Entry { insn: Instruction, text_end: usize }
struct Detail { reg_end: usize, mem_end: usize, access: [OpAccess;5] }
pub struct Retained {
    bits: u32, detail: bool, fast: bool, limit:usize, drop:bool,
    intel_fmt: IntelFormatter, fast_fmt: FastFormatter, factory: InstructionInfoFactory,
    entries: Vec<Entry>, text: String, details: Vec<Detail>, regs: Vec<UsedRegister>, mem: Vec<UsedMemory>,
}
impl Retained {
    fn consume(&mut self, counts: &mut Counts) {
        if self.entries.is_empty() {return;}
        let n=self.entries.len() as u64;
        counts.batches+=1; counts.max_records=counts.max_records.max(n);
        let bytes=self.entries.len()*std::mem::size_of::<Entry>()+self.details.len()*std::mem::size_of::<Detail>()
            +self.regs.len()*std::mem::size_of::<UsedRegister>()+self.mem.len()*std::mem::size_of::<UsedMemory>()+self.text.len();
        counts.live_output_bytes=counts.live_output_bytes.max(bytes as u64);
        let (mut text_start,mut reg_start,mut mem_start)=(0,0,0);
        for (i,entry) in black_box(&self.entries).iter().enumerate() {
            let insn=&entry.insn;
            let text=&black_box(&self.text).as_bytes()[text_start..entry.text_end];
            let mut n=insn.code() as u64 + text.len() as u64 + text.last().copied().unwrap_or(0) as u64;
            text_start=entry.text_end;
            if self.detail {
                let detail=&self.details[i];
                for reg in &self.regs[reg_start..detail.reg_end] { n+=reg.register() as u64 + reg.access() as u64; }
                for mem in &self.mem[mem_start..detail.mem_end] {
                    n=n.wrapping_add(mem.displacement()).wrapping_add(mem.segment() as u64 + mem.base() as u64 + mem.index() as u64 + mem.scale() as u64 + mem.access() as u64);
                }
                for op in 0..insn.op_count() {
                    n=n.wrapping_add(insn.op_kind(op) as u64 + insn.op_register(op) as u64 + detail.access[op as usize] as u64);
                }
                n=n.wrapping_add(insn.rflags_read() as u64 + insn.rflags_modified() as u64 + insn.rflags_undefined() as u64);
                reg_start=detail.reg_end;mem_start=detail.mem_end;
            }
            counts.values=counts.values.wrapping_add(n);
        }
        if self.drop {
            self.entries=Vec::new();self.details=Vec::new();self.regs=Vec::new();self.mem=Vec::new();self.text=String::new();return;
        }
        self.entries.clear();self.details.clear();self.regs.clear();self.mem.clear();self.text.clear();
    }
}
#[no_mangle]
pub extern "C" fn retain_new(bits:u32,detail:bool,fast:bool,limit:usize,drop:bool)->*mut Retained {
    Box::into_raw(Box::new(Retained{bits,detail,fast,limit,drop,intel_fmt:IntelFormatter::new(),fast_fmt:FastFormatter::new(),factory:InstructionInfoFactory::new(),entries:Vec::new(),text:String::new(),details:Vec::new(),regs:Vec::new(),mem:Vec::new()}))
}
#[no_mangle]
pub unsafe extern "C" fn retain_delete(state:*mut Retained) { drop(Box::from_raw(state)); }
#[no_mangle]
pub unsafe extern "C" fn retain_span(state:*mut Retained,bytes:*const u8,len:usize,ip:u64,output:*mut Counts) {
    let s=&mut *state;let counts=&mut *output;
    let data=std::slice::from_raw_parts(bytes,len);
    let mut decoder=Decoder::with_ip(s.bits,data,ip,DecoderOptions::NONE);
    while decoder.can_decode() {
        let off=decoder.position();let instruction=decoder.decode();
        if instruction.is_invalid() {
            s.consume(counts);
            counts.boundary(ip+off as u64,1,false);
            decoder.set_position(off+1).unwrap();decoder.set_ip(ip+off as u64+1);
            continue;
        }
        counts.boundary(instruction.ip(),instruction.len(),true);
        if s.fast { s.fast_fmt.format(&instruction,&mut s.text); }
        else { s.intel_fmt.format(&instruction,&mut s.text); }
        if s.detail {
            let info=s.factory.info(&instruction);
            s.regs.extend_from_slice(info.used_registers());s.mem.extend_from_slice(info.used_memory());
            let mut access=[OpAccess::None;5];
            for i in 0..instruction.op_count(){access[i as usize]=info.op_access(i);}
            s.details.push(Detail{reg_end:s.regs.len(),mem_end:s.mem.len(),access});
        }
        s.entries.push(Entry{insn:instruction,text_end:s.text.len()});
        if s.limit!=0 && s.entries.len()==s.limit {s.consume(counts);}
    }
    s.consume(counts);
}

