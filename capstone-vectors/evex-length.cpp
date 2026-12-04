#define main original_benchmark_main
#include "compare.cpp"
#undef main

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    Api old(argv[1]), candidate(argv[2]);
    const size_t page_size = size_t(sysconf(_SC_PAGESIZE));
    auto *page = static_cast<uint8_t *>(mmap(nullptr, page_size * 2, PROT_READ | PROT_WRITE,
                                             MAP_ANON | MAP_PRIVATE, -1, 0));
    check(page != MAP_FAILED && !mprotect(page + page_size, page_size, PROT_NONE), "inaccessible next page");
    uint64_t tested = 0, accepted = 0, checksum = 0, detailed = 0;
    auto fixed_a=old.next, fixed_b=candidate.next;
    auto public_a=old.sym<decltype(old.next)>("cs_disasm_iter");
    auto public_b=candidate.sym<decltype(candidate.next)>("cs_disasm_iter");
    for (auto mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        for (unsigned opt = 0; opt < 8; ++opt) {
            Session a(old, CS_ARCH_X86, mode), b(candidate, CS_ARCH_X86, mode);
            cs_opt_mnem custom{X86_INS_VPMADD52HUQ, "custom-ifma"};
            for (auto *s : {&a, &b}) {
                if (opt) s->set(CS_OPT_DETAIL, opt == 2 ? CS_OPT_ON | CS_OPT_DETAIL_REAL : CS_OPT_ON);
                if (opt == 3) s->set(CS_OPT_SYNTAX, CS_OPT_SYNTAX_ATT);
                if (opt == 4) s->set(CS_OPT_UNSIGNED, CS_OPT_ON);
                if (opt == 5) s->set(CS_OPT_MNEMONIC, reinterpret_cast<size_t>(&custom));
                if (opt == 6) s->set(CS_OPT_TEXT, CS_OPT_OFF);
                if (opt == 7) s->set(CS_OPT_SKIPDATA, CS_OPT_ON);
            }
            for (unsigned op = 0; op < 256; ++op) for (unsigned mr = 0; mr < 256; ++mr) {
                for (unsigned map : {1u, 2u, 3u, 7u}) {
                    const unsigned selector = (op * 7 + mr * 29 + map * 13 + opt * 3) & 255;
                    uint8_t input[15]{}; unsigned origin=0;
                    const uint8_t lead[] = {0,0,0,0x64,0x67,0xf3,0x48,0x66};
                    if (lead[selector&7]) input[origin++]=lead[selector&7];
                    if ((selector & 31)==29) input[origin++]=0x67;
                    auto *evex=input+origin;
                    evex[0]=0x62; evex[1]=uint8_t((mr&0xf0) | (selector&8) | map);
                    evex[2]=uint8_t(((selector * 43)&0xf8) | ((mr>>1)&3) | (selector&4));
                    evex[3]=uint8_t(selector*17);evex[4]=uint8_t(op);evex[5]=uint8_t(mr);
                    evex[6]=uint8_t(selector);evex[7]=0xff;evex[8]=0x80;
                    const bool control=op==0xc2 && mr==0xc0 && map==1;
                    if (control) {
                        const uint8_t compare[]={0x62,0xf1,0x7e,0x28,0xc2,0xc0,0};
                        memcpy(input,compare,sizeof(compare));
                    }
                    auto next_a=(selector&1)||control?public_a:fixed_a;
                    auto next_b=(selector&1)||control?public_b:fixed_b;
                    const unsigned flags=evex[2];
                    for (const unsigned length : {static_cast<unsigned>(sizeof(input)), selector % unsigned(sizeof(input))}) {
                        uint8_t *start = page + page_size - length;
                        memcpy(start, input, length);
                        const uint8_t *pa=start, *pb=start;
                        size_t la=length, lb=length;
                        uint64_t ia=UINT64_MAX-(selector&255), ib=ia;
                        cs_insn x,y;
                        cs_detail dx,dy;
                        memset(&x,0xa5,sizeof(x)); memset(&y,0xa5,sizeof(y));
                        memset(&dx,0x95,sizeof(dx)); memset(&dy,0x95,sizeof(dy));
                        x.illegal=x.is_alias=x.usesAliasDetails=false;
                        y.illegal=y.is_alias=y.usesAliasDetails=false;
                        x.detail=opt?&dx:nullptr; y.detail=opt?&dy:nullptr;
                        const bool ox=next_a(a.h,&pa,&la,&ia,&x);
                        const bool oy=next_b(b.h,&pb,&lb,&ib,&y);
                        bool same = ox==oy && pa==pb && la==lb && ia==ib && old.error(a.h)==candidate.error(b.h);
                        if (opt && ox && x.id && (selector % 29) == 0) {
                            cs_regs rx{},ry{},wx{},wy{}; uint8_t nx=0,ny=0,mx=0,my=0;
                            same = same && old.regs(a.h,&x,rx,&nx,wx,&mx)==candidate.regs(b.h,&y,ry,&ny,wy,&my) &&
                                   nx==ny && mx==my && !memcmp(rx,ry,sizeof(rx)) && !memcmp(wx,wy,sizeof(wx));
                            ++detailed;
                        }
                        same = same && (x.detail == (opt?&dx:nullptr)) && (y.detail == (opt?&dy:nullptr));
                        x.detail=y.detail=nullptr;
                        if (!same || memcmp(&x,&y,sizeof(x)) || memcmp(&dx,&dy,sizeof(dx))) {
                            fprintf(stderr,"EVEX record mismatch mode=%u option=%u opcode=%02x mr=%02x map=%u flags=%02x bytes=%u\n",
                                    unsigned(mode),opt,op,mr,map,flags,length);
                            return 3;
                        }
                        ++tested; accepted+=ox;
                        checksum=checksum*131+((ox?x.id:0)^la);
                    }
                }
            }
        }
    }
    munmap(page,page_size*2);
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",tested,accepted,detailed,checksum);
}

