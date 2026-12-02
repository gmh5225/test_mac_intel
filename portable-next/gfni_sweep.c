/* Independent public-result oracle for the three byte-lane GFNI instructions. */
#include <capstone/capstone.h>
#include <stdio.h>
#include <string.h>

static int matches(const cs_insn *insn, unsigned id, unsigned length,
		   unsigned width, unsigned k, unsigned zero, unsigned form,
		   unsigned multiply, unsigned text)
{
	if (insn->id != id || insn->size != length || !insn->detail)
		return 0;
	const cs_x86 *x = &insn->detail->x86;
	if (form && (x->encoding.disp_offset != 6 || x->encoding.disp_size != 1)) return 0;
	if (!multiply && (x->encoding.imm_offset != length-1 || x->encoding.imm_size != 1)) return 0;
	if (!text) return x->op_count == 0 && !insn->mnemonic[0] && !insn->op_str[0];
	unsigned masks = 0, memories = 0, immediates = 0, vectors = 0;
	for (unsigned n = 0; n < x->op_count; ++n) {
		const cs_x86_op *op = &x->operands[n];
		if (op->type == X86_OP_REG) {
			if (op->reg >= X86_REG_K0 && op->reg <= X86_REG_K7) {
				if (!k || (unsigned)op->reg != X86_REG_K0 + k ||
				    op->size != width/8 || op->avx_zero_opmask != zero)
					return 0;
				++masks;
			} else {
				if (op->size != width) return 0;
				++vectors;
			}
		} else if (op->type == X86_OP_MEM) {
			const unsigned bytes = form == 2 ? 8 : width;
			const unsigned repetitions = width / 8;
			const x86_avx_bcast bc = repetitions == 2 ? X86_AVX_BCAST_2 :
						 repetitions == 4 ? X86_AVX_BCAST_4 : X86_AVX_BCAST_8;
			if (!form || op->size != bytes || op->mem.disp != (int64_t)(2 * bytes) ||
			    op->avx_bcast != (form == 2 ? bc : X86_AVX_BCAST_INVALID)) return 0;
			++memories;
		} else if (op->type == X86_OP_IMM) {
			if (multiply || op->size != 1 || op->imm != 0x63) return 0;
			++immediates;
		} else return 0;
	}
	return masks == !!k && memories == !!form && immediates == !multiply &&
	       vectors == (form ? 2U : 3U);
}

static int sweep(csh h, unsigned text, unsigned *total)
{
	cs_insn *slot = cs_malloc(h);
	if (!slot) return 0;
	for (unsigned ll=0; ll<3; ++ll)
	for (unsigned k=0; k<=7; ++k)
	for (unsigned z=0; z<=(k!=0); ++z)
	for (unsigned family=0; family<3; ++family)
	for (unsigned form=0; form < (family==2 ? 2U : 3U); ++form) {
		uint8_t b[8] = {0x62, family==2 ? 0xf2 : 0xf3, family==2 ? 0x6d : 0xed,
			(uint8_t)(8|(ll<<5)|k|(z<<7)|((form==2)<<4)),
			family==0 ? 0xce : 0xcf, form ? 0x48 : 0xcb};
		unsigned n=6;
		if (form) b[n++]=2;
		if (family!=2) b[n++]=0x63;
		unsigned id = family==0 ? X86_INS_VGF2P8AFFINEQB :
			      family==1 ? X86_INS_VGF2P8AFFINEINVQB : X86_INS_VGF2P8MULB;
		cs_insn *block = NULL;
		size_t count=cs_disasm(h,b,n,0x1000,1,&block);
		const uint8_t *cursor=b;
		size_t left=n;
		uint64_t ip=0x1000;
		int ok=count==1 && cs_disasm_iter(h,&cursor,&left,&ip,slot) && !left &&
		       ip==0x1000+n && cursor==b+n &&
		       matches(block,id,n,16U<<ll,k,z,form,family==2,text) &&
		       matches(slot,id,n,16U<<ll,k,z,form,family==2,text);
		if (!ok && block && count && block->detail) {
            const cs_x86 *x=&block->detail->x86;
            fprintf(stderr,"id=%u wanted=%u n=%u/%u ops=%u ip=%llu left=%zu imm=%u@%u disp=%u@%u\n",
                    block->id,id,block->size,n,x->op_count,(unsigned long long)ip,left,x->encoding.imm_size,x->encoding.imm_offset,x->encoding.disp_size,x->encoding.disp_offset);
            for (unsigned i=0;i<x->op_count;++i) {
                const cs_x86_op *p=&x->operands[i];
                fprintf(stderr,"op %u: type=%u size=%u reg=%u imm=%lld displacement=%lld broadcast=%u zero=%d\n",
                        i,p->type,p->size,p->reg,(long long)p->imm,(long long)p->mem.disp,p->avx_bcast,p->avx_zero_opmask);
            }
        }
		cs_free(block,count);
		if (!ok) {
			fprintf(stderr,"ll=%u k=%u z=%u family=%u form=%u count=%zu\n",ll,k,z,family,form,count);
			cs_free(slot,1);
			return 0;
		}
		*total += 2;
	}
	cs_free(slot,1);
	return 1;
}

int main(void)
{
	unsigned total=0;
	const cs_mode modes[]={CS_MODE_16,CS_MODE_32,CS_MODE_64};
	for (unsigned m=0; m<3; ++m) {
		csh h=0;
		if (cs_open(CS_ARCH_X86,modes[m],&h)!=CS_ERR_OK ||
		    cs_option(h,CS_OPT_DETAIL,CS_OPT_ON|CS_OPT_DETAIL_REAL)!=CS_ERR_OK) return 2;
		for (unsigned syntax=0; syntax<2; ++syntax) {
			if (syntax) {
				cs_err e=cs_option(h,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT);
				if (e==CS_ERR_X86_ATT || (e==CS_ERR_DIET && cs_support(CS_SUPPORT_DIET))) break;
				if (e!=CS_ERR_OK) return 3;
			}
			for (unsigned text=0; text<2; ++text) {
				if (cs_option(h,CS_OPT_TEXT,text?CS_OPT_ON:CS_OPT_OFF)!=CS_ERR_OK || !sweep(h,text,&total)) {
					fprintf(stderr,"bitness=%u syntax=%u text=%u\n",16U<<m,syntax,text);
					return 4;
				}
			}
		}
		cs_close(&h);
	}
	printf("%u\n",total);
	return 0;
}

