extern "C" {
    fn sample_clock() -> u64;
    fn sample_end(i: usize, start: u64, result: u64);
}
#[no_mangle]
pub unsafe extern "C" fn iced_run_sampled(
    state: *mut std::ffi::c_void,
    input: *const u8,
    length: usize,
    repeats: u32,
    ip: u64,
    output: *mut Result,
    mut ordinal: usize,
    phase: usize,
) {
    let state = &mut *state.cast::<State>();
    let bytes = std::slice::from_raw_parts(input, length);
    let mut result = Result {
        instructions: 0,
        rejected: 0,
        boundaries: 0xcbf29ce484222325,
        values: 0,
    };
    for _ in 0..repeats {
        let mut decoder = Decoder::with_ip(state.bits, bytes, ip, DecoderOptions::NONE);
        let mut instruction = Instruction::default();
        while decoder.can_decode() {
            let index = ordinal;
            ordinal += 1;
            let sampled = (index & 31) == phase;
            let tick = if sampled { sample_clock() } else { 0 };
            let offset = decoder.position();
            decoder.decode_out(&mut instruction);
            let ok = !instruction.is_invalid();
            let size = if ok { instruction.len() } else { 1 };
            result.boundaries = (result.boundaries
                ^ (((offset as u64) << 5) | ((size as u64) << 1) | ok as u64))
                .wrapping_mul(1099511628211);
            if !ok {
                result.rejected += 1;
                decoder.set_position(offset + 1).unwrap();
                decoder.set_ip(ip + offset as u64 + 1);
                if sampled { sample_end(index,tick,result.values ^ result.boundaries); }
                continue;
            }
            result.instructions += 1;
            result.values = result.values.wrapping_add(instruction.code() as u64);
            if state.mode != 0 {
                state.text.clear();
                if state.mode & 8 != 0 { state.fast.format(&instruction, &mut state.text); } else { state.formatter.format(&instruction, &mut state.text); }
                result.values = result.values.wrapping_add(
                    state.text.len() as u64
                        + state.text.as_bytes().last().copied().unwrap_or(0) as u64,
                );
            }
            if (state.mode & 7) >= 2 {
                let info = state.factory.info(&instruction);
                if state.mode & 7 == 3 {
                    std::hint::black_box(&*info);
                    if sampled { sample_end(index,tick,result.values ^ result.boundaries); }
                continue;
                }
                if state.mode & 7 == 2 {
                for r in info.used_registers() {
                    result.values = result
                        .values
                        .wrapping_add(r.register() as u64 + r.access() as u64);
                }
                }
                for m in info.used_memory() {
                    result.values = result.values.wrapping_add(
                        m.segment() as u64 + m.base() as u64 + m.index() as u64 + m.scale() as u64,
                    );
                    result.values = result
                        .values
                        .wrapping_add(m.displacement())
                        .wrapping_add(m.access() as u64 + m.memory_size() as u64);
                }
                for i in 0..instruction.op_count() {
                    result.values = result.values.wrapping_add(
                        instruction.op_kind(i) as u64
                            + instruction.op_register(i) as u64
                            + info.op_access(i) as u64,
                    );
                }
                result.values = result
                    .values
                    .wrapping_add(instruction.immediate64())
                    .wrapping_add(instruction.near_branch_target());
                result.values = result.values.wrapping_add(
                    instruction.rflags_read() as u64
                        + instruction.rflags_modified() as u64
                        + instruction.rflags_undefined() as u64
                        + instruction.flow_control() as u64,
                );
            }
            if sampled { sample_end(index,tick,result.values ^ result.boundaries); }
        }
    }
    *output = result;
}
