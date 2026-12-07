stem = '''	cs_detail *detail = get_detail(MI);
#ifndef CAPSTONE_DIET
	const uint8_t *groups = insns[MI->Opcode].groups;
'''
tail = '''
#else
	detail->groups_count = 0;
#endif
'''
basic = stem + '''
	const uint8_t first = groups[0];
	detail->groups_count = first != 0;
	if (first) {
		detail->groups[0] = first;
		for (unsigned i = 1; groups[i]; ++i)
			add_group(MI, groups[i]);
	}
'''+tail
ret = '''
	if (MI->Opcode == RISCV_JALR) {
		// indirect jumps whose source is ra'''
inverted = '''
	if (MI->Opcode != RISCV_JALR)
		return;
	{
		// indirect jumps whose source is ra'''
same_source = '''		if ((op->type == (riscv_op_type)CS_OP_REG) &&
		    op->reg == RISCV_REG_X1 &&
		    op2->type == (riscv_op_type)CS_OP_IMM && op2->imm == 0 &&
		    dstreg->type == (riscv_op_type)CS_OP_REG &&
		    dstreg->reg == RISCV_REG_X0) {
			add_group(MI, RISCV_GRP_RET);
		} else {
			if (!((dstreg->type == (riscv_op_type)CS_OP_REG) &&
			      dstreg->reg != RISCV_REG_X0 &&
			      (dstreg->access & CS_AC_WRITE))) {
				add_group(MI, RISCV_GRP_JUMP);
			}
		}'''
same_rule = '''		if (dstreg->type != (riscv_op_type)CS_OP_REG) {
			add_group(MI, RISCV_GRP_JUMP);
		} else if (dstreg->reg != RISCV_REG_X0) {
			if (!(dstreg->access & CS_AC_WRITE))
				add_group(MI, RISCV_GRP_JUMP);
		} else if (op->type == (riscv_op_type)CS_OP_REG &&
			   op->reg == RISCV_REG_X1 &&
			   op2->type == (riscv_op_type)CS_OP_IMM && !op2->imm) {
			add_group(MI, RISCV_GRP_RET);
		} else {
			add_group(MI, RISCV_GRP_JUMP);
		}'''
jump_dest = '''		if (dstreg->type == (riscv_op_type)CS_OP_REG &&
		    dstreg->reg != RISCV_REG_X0 && (dstreg->access & CS_AC_WRITE))
			return;
		const bool returns = dstreg->type == (riscv_op_type)CS_OP_REG &&
				     dstreg->reg == RISCV_REG_X0 &&
				     op->type == (riscv_op_type)CS_OP_REG &&
				     op->reg == RISCV_REG_X1 &&
				     op2->type == (riscv_op_type)CS_OP_IMM && !op2->imm;
		add_group(MI, returns ? RISCV_GRP_RET : RISCV_GRP_JUMP);'''
forms = {
    'local-first': (basic,()),
    'local-sentinel': (basic.replace('for (unsigned i = 1; groups[i]; ++i)\n\t\t\tadd_group(MI, groups[i]);',
        'uint8_t group;\n\t\tfor (unsigned i = 1; (group = groups[i]) != 0; ++i)\n\t\t\tadd_group(MI, group);'),()),
    'no-empty-else': (stem + '''
	uint8_t first = groups[0];
	unsigned i = 0;
	detail->groups_count = 0;
	while (first) {
		if (i == 0) {
			detail->groups[0] = first;
			detail->groups_count = 1;
		} else {
			add_group(MI, first);
		}
		first = groups[++i];
	}
'''+tail,()),
    'nonzero-first': (stem + '''
	const uint8_t first = groups[0];
	detail->groups_count = 0;
	if (first) {
		detail->groups[0] = first;
		detail->groups_count = 1;
		for (unsigned i = 1; groups[i]; ++i)
			add_group(MI, groups[i]);
	}
'''+tail,()),
    'inverted-ret': (basic,((ret,inverted),)),
    'classify-dest-first': (basic,((same_source,same_rule),)),
    'single-return-jump': (basic,((same_source,jump_dest),)),
    'gap-check': (stem+'''
	const uint8_t first = groups[0];
	detail->groups_count = first != 0;
	if (first) {
		detail->groups[0] = first;
		for (unsigned i = 1; groups[i]; ++i)
			add_group(MI, groups[i]);
	}
'''+tail, (("\tif (MI->Opcode == RISCV_JAL || MI->Opcode == RISCV_JALR) {", "\tif (MI->Opcode - RISCV_JAL <= RISCV_JALR - RISCV_JAL) {"),)),
}
