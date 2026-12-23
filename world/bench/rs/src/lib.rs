//! Loops over the public APIs of the Rust decoders. Each loop stays inside
//! Rust, so the C boundary is crossed once per batch.
use std::fmt::Write;

#[repr(C)]
pub struct Counts {
    ok: u64,
    bad: u64,
    sum: u64,
}

const SCAN: u32 = 0; // identity and length
const OPERANDS: u32 = 1; // structured operands, no text
const FORMAT: u32 = 2; // text
const DETAIL: u32 = 3; // structured operands and text

fn text_sum(s: &str) -> u64 {
    s.len() as u64 + s.as_bytes().last().copied().unwrap_or(0) as u64
}

// ---------------------------------------------------------------- iced-x86
struct Fast;
impl iced_x86::SpecializedFormatterTraitOptions for Fast {
    const ENABLE_DB_DW_DD_DQ: bool = false;
    unsafe fn verify_output_has_enough_bytes_left() -> bool {
        false
    }
}

fn iced(mode: u32, bits: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
    use iced_x86::*;
    let mut text = String::with_capacity(512);
    let mut formatter = SpecializedFormatter::<Fast>::new();
    let mut insn = Instruction::default();
    for _ in 0..repeats {
        let mut decoder = Decoder::with_ip(bits, bytes, 0x100000, DecoderOptions::NONE);
        while decoder.can_decode() {
            decoder.decode_out(&mut insn);
            if insn.is_invalid() {
                out.bad += 1;
                let next = decoder.position() - insn.len() + 1;
                decoder.try_set_position(next).unwrap();
                decoder.set_ip(0x100000 + next as u64);
                continue;
            }
            out.ok += 1;
            out.sum = out.sum.wrapping_add(insn.code() as u64);
            if mode == OPERANDS || mode == DETAIL {
                for i in 0..insn.op_count() {
                    let kind = insn.op_kind(i);
                    out.sum = out.sum.wrapping_add(kind as u64);
                    match kind {
                        OpKind::Register => out.sum = out.sum.wrapping_add(insn.op_register(i) as u64),
                        OpKind::Memory => {
                            out.sum = out.sum.wrapping_add(
                                insn.memory_base() as u64
                                    + insn.memory_index() as u64
                                    + insn.memory_index_scale() as u64,
                            );
                            out.sum = out.sum.wrapping_add(insn.memory_displacement64());
                        }
                        OpKind::NearBranch16 | OpKind::NearBranch32 | OpKind::NearBranch64 => {
                            out.sum = out.sum.wrapping_add(insn.near_branch_target())
                        }
                        OpKind::Immediate8
                        | OpKind::Immediate8_2nd
                        | OpKind::Immediate16
                        | OpKind::Immediate32
                        | OpKind::Immediate64
                        | OpKind::Immediate8to16
                        | OpKind::Immediate8to32
                        | OpKind::Immediate8to64
                        | OpKind::Immediate32to64 => out.sum = out.sum.wrapping_add(insn.immediate(i)),
                        _ => {}
                    }
                }
            }
            if mode == FORMAT || mode == DETAIL {
                text.clear();
                formatter.format(&insn, &mut text);
                out.sum = out.sum.wrapping_add(text_sum(&text));
            }
        }
    }
}

// ------------------------------------------------------------- yaxpeax-x86
macro_rules! yaxpeax_x86 {
    ($name:ident, $module:ident, $word:ty) => {
        fn $name(mode: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
            use yaxpeax_arch::{Arch, Decoder, Reader, U8Reader};
            use yaxpeax_x86::$module as x;
            let decoder = <x::Arch as Arch>::Decoder::default();
            let mut buf = x::InstructionTextBuffer::new();
            let mut insn = x::Instruction::default();
            for _ in 0..repeats {
                let mut offset = 0usize;
                let mut reader = U8Reader::new(bytes);
                loop {
                    match decoder.decode_into(&mut insn, &mut reader) {
                        Ok(()) => {
                            out.ok += 1;
                            out.sum = out.sum.wrapping_add(insn.opcode() as u64);
                            if mode == OPERANDS || mode == DETAIL {
                                for i in 0..insn.operand_count() {
                                    out.sum = out.sum.wrapping_add($name::operand(insn.operand(i)));
                                }
                            }
                            if mode == FORMAT || mode == DETAIL {
                                let text = buf
                                    .format_inst(&insn.display_with(x::DisplayStyle::Intel))
                                    .unwrap();
                                out.sum = out.sum.wrapping_add(text_sum(text));
                            }
                        }
                        Err(x::DecodeError::ExhaustedInput) => break,
                        Err(_) => {
                            out.bad += 1;
                            let update = Reader::<$word, u8>::total_offset(&mut reader)
                                - Reader::<$word, u8>::offset(&mut reader)
                                + 1;
                            offset += update as usize;
                            reader = U8Reader::new(&bytes[offset..]);
                        }
                    }
                }
            }
        }
        mod $name {
            use yaxpeax_x86::$module::Operand;
            #[inline(always)]
            pub fn operand(o: Operand) -> u64 {
                match o {
                    Operand::ImmediateI8 { imm } => imm as i64 as u64,
                    Operand::ImmediateU8 { imm } => imm as u64,
                    Operand::ImmediateI16 { imm } => imm as i64 as u64,
                    Operand::ImmediateU16 { imm } => imm as u64,
                    Operand::ImmediateI32 { imm } => imm as i64 as u64,
                    Operand::ImmediateU32 { imm } => imm as u64,
                    Operand::Register { reg } => reg.num() as u64,
                    Operand::RegisterMaskMerge { reg, mask, .. } => reg.num() as u64 + mask.num() as u64,
                    Operand::AbsoluteU32 { addr } => addr as u64,
                    Operand::MemDeref { base } => base.num() as u64,
                    Operand::Disp { base, disp } => base.num() as u64 + disp as i64 as u64,
                    Operand::MemIndexScale { index, scale } => index.num() as u64 + scale as u64,
                    Operand::MemIndexScaleDisp { index, scale, disp } => {
                        (index.num() as u64 + scale as u64).wrapping_add(disp as i64 as u64)
                    }
                    Operand::MemBaseIndexScale { base, index, scale } => {
                        base.num() as u64 + index.num() as u64 + scale as u64
                    }
                    Operand::MemBaseIndexScaleDisp { base, index, scale, disp } => {
                        (base.num() as u64 + index.num() as u64 + scale as u64).wrapping_add(disp as i64 as u64)
                    }
                    _ => 1,
                }
            }
        }
    };
}
yaxpeax_x86!(yax64, long_mode, u64);
yaxpeax_x86!(yax32, protected_mode, u32);

// ------------------------------------------------------------------ exarmo
macro_rules! exarmo_operand {
    ($m:ident) => {
        |o: &$m::Operand| -> u64 {
            match o {
                $m::Operand::Reg(r) => r.reg.num() as u64,
                $m::Operand::Imm { value, .. } => *value as u64,
                $m::Operand::Label { offset, .. } => *offset as u64,
                $m::Operand::Mem(m) => {
                    m.base.num() as u64
                        + match m.offset {
                            $m::Offset::Imm { value, .. } => value as u64 & 0xffff,
                            _ => 1,
                        }
                }
                _ => 1,
            }
        }
    };
}

fn exarmo64(mode: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
    use exarmo_aarch64 as x;
    let operand = exarmo_operand!(x);
    let mut text = String::with_capacity(256);
    for _ in 0..repeats {
        let mut address = 0x100000u64;
        for word in bytes.chunks_exact(4) {
            let word = u32::from_le_bytes(word.try_into().unwrap());
            match x::decode_word(word) {
                Ok(insn) => {
                    out.ok += 1;
                    out.sum = out.sum.wrapping_add(insn.encoding() as u64);
                    if mode == OPERANDS || mode == DETAIL {
                        for o in insn.operands().as_slice() {
                            out.sum = out.sum.wrapping_add(operand(o));
                        }
                    }
                    if mode == FORMAT || mode == DETAIL {
                        text.clear();
                        write!(text, "{}", insn.at(address)).unwrap();
                        out.sum = out.sum.wrapping_add(text_sum(&text));
                    }
                }
                Err(_) => out.bad += 1,
            }
            address += 4;
        }
    }
}

fn exarmo_a32(mode: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
    use exarmo_aarch32 as x;
    let operand = exarmo_operand!(x);
    let mut text = String::with_capacity(256);
    for _ in 0..repeats {
        let mut address = 0x100000u64;
        for word in bytes.chunks_exact(4) {
            let word = u32::from_le_bytes(word.try_into().unwrap());
            match x::a32::decode_word(word) {
                Ok(insn) => {
                    out.ok += 1;
                    out.sum = out.sum.wrapping_add(insn.encoding() as u64);
                    if mode == OPERANDS || mode == DETAIL {
                        for o in insn.operands().as_slice() {
                            out.sum = out.sum.wrapping_add(operand(o));
                        }
                    }
                    if mode == FORMAT || mode == DETAIL {
                        text.clear();
                        write!(text, "{}", insn.at(address)).unwrap();
                        out.sum = out.sum.wrapping_add(text_sum(&text));
                    }
                }
                Err(_) => out.bad += 1,
            }
            address += 4;
        }
    }
}

fn exarmo_t32(mode: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
    use exarmo_aarch32 as x;
    let operand = exarmo_operand!(x);
    let mut text = String::with_capacity(256);
    for _ in 0..repeats {
        let mut state = x::ItState::Outside;
        let mut at = 0usize;
        while at + 2 <= bytes.len() {
            match x::t32::decode_bytes(&bytes[at..], state) {
                Ok(insn) => {
                    let first = u16::from_le_bytes([bytes[at], bytes[at + 1]]);
                    out.ok += 1;
                    out.sum = out.sum.wrapping_add(insn.encoding() as u64);
                    if mode == OPERANDS || mode == DETAIL {
                        for o in insn.operands().as_slice() {
                            out.sum = out.sum.wrapping_add(operand(o));
                        }
                    }
                    if mode == FORMAT || mode == DETAIL {
                        text.clear();
                        write!(text, "{}", insn.at(0x100000 + at as u64)).unwrap();
                        out.sum = out.sum.wrapping_add(text_sum(&text));
                    }
                    state = state.after(&insn);
                    at += x::t32::length(first) as usize;
                }
                Err(_) => {
                    out.bad += 1;
                    state = x::ItState::Outside;
                    at += 2;
                }
            }
        }
    }
}

// ------------------------------------------------------------- yaxpeax-arm
fn yax_a64(mode: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
    use yaxpeax_arch::{Decoder, U8Reader};
    use yaxpeax_arm::armv8::a64 as x;
    let decoder = x::InstDecoder::default();
    let mut text = String::with_capacity(256);
    let mut insn = x::Instruction::default();
    for _ in 0..repeats {
        for word in bytes.chunks_exact(4) {
            let mut reader = U8Reader::new(word);
            match decoder.decode_into(&mut insn, &mut reader) {
                Ok(()) => {
                    out.ok += 1;
                    out.sum = out.sum.wrapping_add(match insn.opcode {
                        x::Opcode::Bcc(c) => c as u64,
                        ref o => unsafe { *(o as *const _ as *const u8) as u64 },
                    });
                    if mode == OPERANDS || mode == DETAIL {
                        for o in insn.operands.iter() {
                            out.sum = out.sum.wrapping_add(match o {
                                x::Operand::Nothing => break,
                                x::Operand::Register(_, n) => *n as u64,
                                x::Operand::Immediate(n) => *n as u64,
                                x::Operand::RegPreIndex(n, o, _) => (*n as u64).wrapping_add(*o as u64),
                                _ => 1,
                            });
                        }
                    }
                    if mode == FORMAT || mode == DETAIL {
                        text.clear();
                        write!(text, "{}", insn).unwrap();
                        out.sum = out.sum.wrapping_add(text_sum(&text));
                    }
                }
                Err(_) => out.bad += 1,
            }
        }
    }
}

fn yax_a32(mode: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
    use yaxpeax_arch::{Decoder, U8Reader};
    use yaxpeax_arm::armv7 as x;
    let decoder = x::InstDecoder::default();
    let mut text = String::with_capacity(256);
    let mut insn = x::Instruction::default();
    for _ in 0..repeats {
        for word in bytes.chunks_exact(4) {
            let mut reader = U8Reader::new(word);
            match decoder.decode_into(&mut insn, &mut reader) {
                Ok(()) => {
                    out.ok += 1;
                    out.sum = out.sum.wrapping_add(insn.condition as u64);
                    if mode == OPERANDS || mode == DETAIL {
                        for o in insn.operands.iter() {
                            out.sum = out.sum.wrapping_add(match o {
                                x::Operand::Nothing => break,
                                x::Operand::Reg(r) => r.number() as u64,
                                x::Operand::Imm12(n) => *n as u64,
                                x::Operand::Imm32(n) => *n as u64,
                                _ => 1,
                            });
                        }
                    }
                    if mode == FORMAT || mode == DETAIL {
                        text.clear();
                        write!(text, "{}", insn).unwrap();
                        out.sum = out.sum.wrapping_add(text_sum(&text));
                    }
                }
                Err(_) => out.bad += 1,
            }
        }
    }
}

/// # Safety
/// `bytes` must point to `len` readable bytes and `out` to a `Counts`.
#[unsafe(no_mangle)]
pub unsafe extern "C" fn rs_run(
    lib: *const std::ffi::c_char,
    arch: *const std::ffi::c_char,
    mode: u32,
    bytes: *const u8,
    len: usize,
    repeats: u32,
    out: *mut Counts,
) -> i32 {
    let (lib, arch, bytes, out) = unsafe {
        (
            std::ffi::CStr::from_ptr(lib).to_str().unwrap(),
            std::ffi::CStr::from_ptr(arch).to_str().unwrap(),
            std::slice::from_raw_parts(bytes, len),
            &mut *out,
        )
    };
    match (lib, arch) {
        ("iced", "x64") => iced(mode, 64, bytes, repeats, out),
        ("iced", "x32") => iced(mode, 32, bytes, repeats, out),
        ("yaxpeax", "x64") => yax64(mode, bytes, repeats, out),
        ("yaxpeax", "x32") => yax32(mode, bytes, repeats, out),
        ("yaxpeax", "a64") => yax_a64(mode, bytes, repeats, out),
        ("yaxpeax", "a32") => yax_a32(mode, bytes, repeats, out),
        ("exarmo", "a64") => exarmo64(mode, bytes, repeats, out),
        ("exarmo", "a32") => exarmo_a32(mode, bytes, repeats, out),
        ("exarmo", "t32") => exarmo_t32(mode, bytes, repeats, out),
        _ => return 1,
    }
    let _ = SCAN;
    0
}
