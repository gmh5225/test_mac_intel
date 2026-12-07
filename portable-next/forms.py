first = """	cs_detail *detail = get_detail(MI);
#ifndef CAPSTONE_DIET
	const uint8_t *groups = insns[MI->Opcode].groups;
	const uint8_t group = groups[0];
	detail->groups_count = group != 0;
	if (group) {
		detail->groups[0] = group;
		for (unsigned i = 1; groups[i]; ++i)
			add_group(MI, groups[i]);
	}
#else
	detail->groups_count = 0;
#endif
"""
ordinary = """	get_detail(MI)->groups_count = 0;

#ifndef CAPSTONE_DIET
	int i = 0;
	while (insns[MI->Opcode].groups[i] != 0) {
		add_group(MI, insns[MI->Opcode].groups[i]);
		i++;
	}
#endif
"""
begin = '// calls are implemented in RISCV as plain jumps'
end = 'static inline void RISCV_add_adhoc_groups(MCInst *MI)\n{'
body = """static inline bool RISCV_writes_link(const cs_riscv_op *destination)
{
	return destination->type == RISCV_OP_REG &&
	       destination->reg != RISCV_REG_X0 &&
	       (destination->access & CS_AC_WRITE);
}

/* Classify link writes and recognized returns using the final detail operands. */
static inline void RISCV_add_control_flow_groups(MCInst *MI)
{
	switch (MI->Opcode) {
	case RISCV_JAL:
		if (RISCV_writes_link(RISCV_get_detail_op_at(MI, 0)))
			add_group(MI, RISCV_GRP_CALL);
		add_group(MI, RISCV_GRP_BRANCH_RELATIVE);
		break;
	case RISCV_JALR: {
		const cs_riscv_op *dst = RISCV_get_detail_op_at(MI, 0);
		const cs_riscv_op *src = RISCV_get_detail_op_at(MI, 1);
		const cs_riscv_op *offset = RISCV_get_detail_op_at(MI, 2);
		if (RISCV_writes_link(dst))
			add_group(MI, RISCV_GRP_CALL);
		else if (dst->type == RISCV_OP_REG && dst->reg == RISCV_REG_X0 &&
			 src->type == RISCV_OP_REG && src->reg == RISCV_REG_X1 &&
			 offset->type == RISCV_OP_IMM && offset->imm == 0)
			add_group(MI, RISCV_GRP_RET);
		else
			add_group(MI, RISCV_GRP_JUMP);
		break;
	}
	case RISCV_C_JR: {
		const cs_riscv_op *src = RISCV_get_detail_op_at(MI, 0);
		add_group(MI, src->type == RISCV_OP_REG && src->reg == RISCV_REG_X1 ?
			      RISCV_GRP_RET : RISCV_GRP_JUMP);
		break;
	}
	default:
		break;
	}
}

"""
old_calls = '	RISCV_add_call_group(MI);\n	RISCV_add_ret_group(MI);'
new_calls = '	RISCV_add_control_flow_groups(MI);'
combine_added = """	case RISCV_JAL:
	case RISCV_JALR: {
		const cs_riscv_op *dst = RISCV_get_detail_op_at(MI, 0);
		const bool call = RISCV_writes_link(dst);
		if (call)
			add_group(MI, RISCV_GRP_CALL);
		if (MI->Opcode == RISCV_JAL) {
			add_group(MI, RISCV_GRP_BRANCH_RELATIVE);
			break;
		}
		if (call)
			break;
		const cs_riscv_op *src = RISCV_get_detail_op_at(MI, 1);
		const cs_riscv_op *offset = RISCV_get_detail_op_at(MI, 2);
		const bool returns = dst->type == RISCV_OP_REG && dst->reg == RISCV_REG_X0 &&
				     src->type == RISCV_OP_REG && src->reg == RISCV_REG_X1 &&
				     offset->type == RISCV_OP_IMM && offset->imm == 0;
		add_group(MI, returns ? RISCV_GRP_RET : RISCV_GRP_JUMP);
		break;
	}
"""
head = body.index('	case RISCV_JAL:')
finish = body.index('	case RISCV_C_JR:')
combined = body[:head]+combine_added+body[finish:]

forms = {
    'control-flow': (ordinary, ((old_calls,new_calls),), body),
    'control-flow-first-group': (first, ((old_calls,new_calls),), body),
    'merged-jump': (ordinary, ((old_calls,new_calls),), combined),
    'merged-jump-first-group': (first, ((old_calls,new_calls),), combined),
}
