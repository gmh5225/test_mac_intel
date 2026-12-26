use iced_x86::*;
#[unsafe(no_mangle)]
pub unsafe extern "C" fn iced_sizes(bits: u32, p: *const u8, n: usize, dest: *mut u8) {
    let mut d = Decoder::with_ip(
        bits,
        std::slice::from_raw_parts(p, n),
        0x100000,
        DecoderOptions::NONE,
    );
    let mut i = Instruction::default();
    for pos in 0..n {
        d.try_set_position(pos).unwrap();
        d.set_ip(0x100000 + pos as u64);
        d.decode_out(&mut i);
        dest.add(pos)
            .write(if i.is_invalid() { 0 } else { i.len() as u8 });
    }
}
#[unsafe(no_mangle)]
pub unsafe extern "C" fn iced_desc(
    bits: u32,
    p: *const u8,
    n: usize,
    offset: usize,
    dest: *mut u8,
) {
    let mut result = String::new();
    for flags in [DecoderOptions::NONE, DecoderOptions::NO_INVALID_CHECK] {
        let mut d = Decoder::with_ip(
            bits,
            std::slice::from_raw_parts(p.add(offset), n - offset),
            0x100000 + offset as u64,
            flags,
        );
        let i = d.decode();
        if i.is_invalid() {
            result += &format!("{:?}({})", d.last_error(), i.len());
        } else {
            result += &format!("{:?}({}) ", i.code(), i.len());
            IntelFormatter::new().format(&i, &mut result);
            break;
        }
        if flags == 0 {
            result += " relaxed=";
        }
    }
    let bytes = result.as_bytes();
    assert!(bytes.len() < 512);
    std::ptr::copy_nonoverlapping(bytes.as_ptr(), dest, bytes.len());
    dest.add(bytes.len()).write(0);
}
