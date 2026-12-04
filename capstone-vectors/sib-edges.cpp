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
            for (unsigned op=0;op<16;++op) for (unsigned sib=0;sib<256;++sib) {
                for (unsigned form=0;form<16;++form) {
                    const unsigned map=form,flags=sib,selector=op*17+sib+form*23;
                    uint8_t input[15]{};unsigned pos=0;
                    if (form&4) input[pos++]=0x67;
                    if (form&8) input[pos++]=0x64;
                    if (mode==CS_MODE_64 && (op&1)) input[pos++]=uint8_t(0x40|(selector&15));
                    static const uint8_t legacy[]={0x8b,0x89,0x01,0x2b,0x83,0xf6,0xff,0xc7};
                    static const uint8_t second[]={0xaf,0xa3,0x40,0x45,0x10,0x11,0x28,0x29};
                    if(op<8) input[pos++]=legacy[op];
                    else { input[pos++]=0x0f; input[pos++]=second[op-8]; }
                    const unsigned mr=((form&3)<<6)|((selector&7)<<3)|4;
                    input[pos++]=uint8_t(mr);input[pos++]=uint8_t(sib);
                    for (unsigned i=pos;i<15;++i) input[i]=uint8_t(i&1?0x80:0xff);
                    auto next_a=(selector&1)?public_a:fixed_a;
                    auto next_b=(selector&1)?public_b:fixed_b;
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
                            fprintf(stderr,"SIB record mismatch mode=%u option=%u opcode=%02x mr=%02x map=%u flags=%02x bytes=%u\n",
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

