use iced_x86::{Decoder, DecoderOptions, Formatter, GasFormatter, OpKind};

fn main() {
    let mut formatter = GasFormatter::new();
    formatter.options_mut().set_uppercase_hex(false);
    formatter.options_mut().set_hex_prefix("0x");
    formatter.options_mut().set_hex_suffix("");
    formatter.options_mut().set_leading_zeros(false);
    formatter.options_mut().set_small_hex_numbers_in_decimal(true);
    let mut cases = 0;
    for bitness in [16, 32, 64] {
        for opcode in [0xe4, 0xe5, 0xe6, 0xe7, 0xcd, 0xc2, 0xca] {
            for value in [0u16, 1, 8, 9, 10, 0x12, 0xab, 0xff, 0xa55a, 0xffff] {
                let length = if matches!(opcode, 0xc2 | 0xca) { 3 } else { 2 };
                if length == 2 && value > 255 { continue; }
                let code = [opcode, value as u8, (value >> 8) as u8];
                let mut decoder = Decoder::new(bitness, &code[..length], DecoderOptions::NONE);
                let insn = decoder.decode();
                assert!(!insn.is_invalid() && insn.len() == length);
                let op = insn.op_kinds().position(|k| matches!(k,OpKind::Immediate8 | OpKind::Immediate16)).unwrap() as u32;
                assert_eq!(insn.immediate(op), u64::from(value));
                let mut text = String::new();
                formatter.format(&insn, &mut text);
                let expected = if value <= 9 { format!("{}{}", "$", value) } else { format!("$0x{:x}", value) };
                assert!(text.split(|c: char| c == ',' || c.is_whitespace()).any(|s| s == expected), "{}", text);
                cases += 1;
            }
        }
    }
    assert_eq!(cases, 180);
    println!("{}", cases);
}
