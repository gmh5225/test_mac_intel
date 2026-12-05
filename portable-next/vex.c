#include <capstone/capstone.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#ifdef FIXED_ITER
extern bool X86_disasmIter32(csh,const uint8_t **,size_t *,uint64_t *,cs_insn *);
#define iterate X86_disasmIter32
#else
#define iterate cs_disasm_iter
#endif
static uint64_t hash=UINT64_C(14695981039346656037);
static void add(uint64_t v){hash=(hash^v)*UINT64_C(1099511628211);}
int main(void)
{
    csh h;
    if(cs_open(CS_ARCH_X86,CS_MODE_32,&h)!=CS_ERR_OK)return 1;
    cs_insn *old=cs_malloc(h);
    if(!old||old->detail||cs_option(h,CS_OPT_DETAIL,CS_OPT_ON)!=CS_ERR_OK)return 2;
    cs_insn *full=cs_malloc(h);
    if(!full||!full->detail)return 3;
    unsigned good=0,decoded=0,seen=0;
    const uint32_t values[]={0,9,10,127,128,0x7fffffff,0x80000000,0xffffffff};
    const uint8_t ops[]={0xf5,0xfe,0xfd,0x6f,0x7f,0xe5,0xd5,0xfc};
    for(unsigned state=0;state!=4;++state){
        cs_insn *out=state&1?old:full;cs_detail *storage=out->detail;
        if(cs_option(h,CS_OPT_DETAIL,state>=2?CS_OPT_ON:CS_OPT_OFF)!=CS_ERR_OK)return 4;
        for(unsigned i=0;i<sizeof(ops);++i)for(unsigned r=0;r<8;++r)
            for(unsigned v=0;v<sizeof(values)/sizeof(values[0]);++v){
                uint8_t b[8]={0xc5,0xfd,ops[i],(uint8_t)(5+8*r)};
                for(unsigned j=0;j!=4;++j)b[4+j]=(uint8_t)(values[v]>>(8*j));
                for(size_t n=0;n<=sizeof(b);++n){
                    const uint8_t *cursor=b;size_t left=n;uint64_t address=UINT64_C(0xfffffffe);
                    memset(out,0,sizeof(*out));out->detail=storage;if(storage)memset(storage,0,sizeof(*storage));
                    bool ok=iterate(h,&cursor,&left,&address,out);
                    if(out->detail!=storage)return 5;
                    ++seen;add(ok);add(n-left);add(address);add(cs_errno(h));
                    if(!ok)continue;
                    if(n!=8||out->size!=8||left||cursor!=b+8||memcmp(b,out->bytes,8))return 6;
                    ++decoded;add(out->id);add(out->alias_id);
                    for(const char *s=out->mnemonic;*s;++s)add((unsigned char)*s);
                    for(const char *s=out->op_str;*s;++s)add((unsigned char)*s);
                    if(state==2){
                        const cs_x86 *x=&storage->x86;add(x->op_count);add(x->modrm);add(x->disp);
                        for(unsigned j=0;j<x->op_count;++j)if(x->operands[j].type==X86_OP_MEM){
                            const x86_op_mem *mem=&x->operands[j].mem;
                            if(x->addr_size!=4 || mem->base!=X86_REG_INVALID || mem->index!=X86_REG_INVALID ||
                               mem->disp!=(int32_t)values[v] || x->encoding.modrm_offset!=3 ||
                               x->encoding.disp_offset!=4 || x->encoding.disp_size!=4)return 7;
                            ++good;
                        }
                    }
                }
            }
    }
    cs_free(old,1);cs_free(full,1);cs_close(&h);
    printf("%u %u %u %" PRIu64 "\n",seen,decoded,good,hash);
    return seen==18432?0:8;
}

