
#[cfg(test)]
mod gas_test {
    use super::*;
    #[test]
    fn at_and_t_operand_order() {
        let bytes = [0x83, 0xc0, 0x01];
        let insn = Decoder::new(32, &bytes, DecoderOptions::NONE).decode();
        let mut text = String::new();
        GasFormatter::new().format(&insn, &mut text);
        assert!(text.starts_with("add") && text.find("$1").unwrap() < text.find("%eax").unwrap(), "{}", text);
        println!("gas_example={}", text);
    }
}
