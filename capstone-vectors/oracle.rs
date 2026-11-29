use iced_x86::{Decoder, DecoderOptions, OpCodeOperandKind};
use std::io::{self, BufRead, BufWriter, Write};
fn main() {
    let mut out = BufWriter::new(io::stdout().lock());
    for line in io::stdin().lock().lines() {
        let line = line.unwrap();
        let (bits, hex) = line.split_once(' ').unwrap();
        let raw: Vec<u8> = (0..hex.len()).step_by(2).map(|i| u8::from_str_radix(&hex[i..i + 2], 16).unwrap()).collect();
        let insn = Decoder::new(bits.parse().unwrap(), &raw, DecoderOptions::NONE).decode();
        let slot = insn.op_code().op_kinds().iter().position(|k| matches!(k, OpCodeOperandKind::xmm_is4 | OpCodeOperandKind::ymm_is4 | OpCodeOperandKind::xmm_is5 | OpCodeOperandKind::ymm_is5));
        if insn.is_invalid() || insn.len() != raw.len() || slot.is_none() {
            writeln!(out, "-").unwrap();
        } else {
            let index = slot.unwrap() as u32;
            writeln!(out, "{} {} {:?} {:?}", insn.len(), index, insn.mnemonic(), insn.op_register(index)).unwrap();
        }
    }
}
