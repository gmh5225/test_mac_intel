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

// An operand that a decoder returns as an enum goes through black_box: it has
// to exist in memory, but the client does not branch on what it is.

fn text_sum(s: &str) -> u64 {
    // Touch the text and nothing more, as in c_rivals.c.
    s.as_bytes().first().copied().unwrap_or(0) as u64
}

// ---------------------------------------------------------------- iced-x86
struct Fast;
impl iced_x86::SpecializedFormatterTraitOptions for Fast {
    const ENABLE_DB_DW_DD_DQ: bool = false;
    unsafe fn verify_output_has_enough_bytes_left() -> bool {
        false
    }
}

fn boundaries(bits: u32, bytes: &[u8], out: &mut Counts) {
    use iced_x86::*;
    let mut decoder = Decoder::with_ip(bits, bytes, 0x100000, DecoderOptions::NONE);
    let mut insn = Instruction::default();
    while decoder.can_decode() {
        let pos = decoder.position();
        decoder.decode_out(&mut insn);
        let ok = !insn.is_invalid();
        if ok {
            out.ok += 1;
        } else {
            out.bad += 1;
            decoder.try_set_position(pos + 1).unwrap();
            decoder.set_ip(0x100000 + pos as u64 + 1);
        }
        let size = (decoder.position() - pos) as u64;
        out.sum = (out.sum ^ (2 * size + ok as u64)).wrapping_mul(1099511628211);
    }
}

// Keep the original compact operand loop. Also time the same formatter
// with instruction access info requested, under a separate name.
fn iced<const INFO: bool>(mode: u32, bits: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
    use iced_x86::*;
    let mut text = String::with_capacity(512);
    let mut formatter = SpecializedFormatter::<Fast>::new();
    let mut factory = INFO.then(InstructionInfoFactory::new);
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
                // The type of every operand and one word of its value, as in
                // c_rivals.c.
                for i in 0..insn.op_count() {
                    out.sum = out
                        .sum
                        .wrapping_add(insn.op_kind(i) as u64 + insn.op_register(i) as u64);
                }
                out.sum = out.sum.wrapping_add(insn.memory_displacement64());
                if let Some(f) = &mut factory {
                    let info = f.info(&insn);
                    for i in 0..insn.op_count() {
                        out.sum = out.sum.wrapping_add(info.op_access(i) as u64);
                    }
                    std::hint::black_box(info.used_registers());
                    std::hint::black_box(info.used_memory());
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
                                    std::hint::black_box(&insn.operand(i));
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
    };
}
yaxpeax_x86!(yax64, long_mode, u64);
yaxpeax_x86!(yax32, protected_mode, u32);

// ------------------------------------------------------------------ exarmo
fn exarmo64(mode: u32, bytes: &[u8], repeats: u32, out: &mut Counts) {
    use exarmo_aarch64 as x;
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
                        std::hint::black_box(insn.operands().as_slice());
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
                        std::hint::black_box(insn.operands().as_slice());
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
                        std::hint::black_box(insn.operands().as_slice());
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
                        std::hint::black_box(&insn.operands);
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
                        std::hint::black_box(&insn.operands);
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
        ("iced", "x64") if mode == 4 => boundaries(64, bytes, out),
        ("iced", "x32") if mode == 4 => boundaries(32, bytes, out),
        ("iced", "x16") if mode == 4 => boundaries(16, bytes, out),
        ("iced", "x64") => iced::<false>(mode, 64, bytes, repeats, out),
        ("iced", "x32") => iced::<false>(mode, 32, bytes, repeats, out),
        ("iced", "x16") => iced::<false>(mode, 16, bytes, repeats, out),
        ("iced-info", "x64") => iced::<true>(mode, 64, bytes, repeats, out),
        ("iced-info", "x32") => iced::<true>(mode, 32, bytes, repeats, out),
        ("iced-info", "x16") => iced::<true>(mode, 16, bytes, repeats, out),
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

#[path = "../../../audit/audit.rs"]
mod audit;
