#include <algorithm>
#define main previous_public_records_main
#include "public-records.cpp"
#undef main
#include <array>
#include <map>
#include <cinttypes>
#include <sys/mman.h>
#include <unistd.h>

struct Pair {
    Api a,b;
    uint64_t tests=0,valid=0;
    bool backed=false;
    Pair(const char *left,const char *right,cs_mode mode,unsigned state):a(left,mode),b(right,mode),backed(state==1 || state==3 || state==4) {
        for (Api *s : {&a,&b}) {
            if (s->option(s->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT) ||
                s->option(s->handle,CS_OPT_DETAIL,(state==0 || state==4) ? CS_OPT_OFF : (state==3 || state==5) ? CS_OPT_DETAIL_REAL : CS_OPT_ON))
                throw std::runtime_error("option");
        }
    }
    size_t run(const uint8_t *code,size_t size,uint64_t ip,std::string *kind=nullptr) {
        cs_insn ins[2];cs_detail det[2];const uint8_t *p[]={code,code};size_t n[]={size,size};uint64_t addr[]={ip,ip};bool ok[2];
        int seed=0x5a;
        for (unsigned i=0;i<2;i++) {
            Api &s=i?b:a;
            memset(&ins[i],seed,sizeof(cs_insn));memset(&det[i],seed,sizeof(cs_detail));
            ins[i].illegal=ins[i].is_alias=ins[i].usesAliasDetails=false;
            ins[i].detail=backed ? &det[i] : nullptr;
            ok[i]=s.iter(s.handle,&p[i],&n[i],&addr[i],&ins[i]);
            if(ins[i].detail!=(backed ? &det[i] : nullptr))throw std::runtime_error("storage ownership");
            ins[i].detail=nullptr;
        }
        if(ok[0]!=ok[1] || p[0]!=p[1] || n[0]!=n[1] || addr[0]!=addr[1] || a.error(a.handle)!=b.error(b.handle) ||
           memcmp(&ins[0],&ins[1],sizeof(cs_insn)) || memcmp(&det[0],&det[1],sizeof(cs_detail))) {
            fprintf(stderr,"mismatch ip 0x%" PRIx64 " size %zu storage %d bytes",ip,size,backed);
            for(size_t i=0;i<std::min<size_t>(size,15);++i) fprintf(stderr," %02x",code[i]);
            fprintf(stderr,"\nold %u %.31s %.159s / new %u %.31s %.159s\n",ins[0].id,ins[0].mnemonic,ins[0].op_str,ins[1].id,ins[1].mnemonic,ins[1].op_str);
            auto diff=[](const void *l,const void *r,size_t len){auto x=(const uint8_t*)l;auto y=(const uint8_t*)r;for(size_t i=0;i<len;++i)if(x[i]!=y[i]){fprintf(stderr,"byte %zu: %02x %02x\n",i,x[i],y[i]);break;}};
            diff(ins,ins+1,sizeof(cs_insn));diff(det,det+1,sizeof(cs_detail));throw std::runtime_error("public record mismatch");
        }
        if(kind && ok[0]) {
            *kind=ins[0].mnemonic;
            *kind += "/";
            for(unsigned i=0;i<det[0].x86.op_count;++i){
                auto t=det[0].x86.operands[i].type;
                *kind += t==X86_OP_MEM?'m':t==X86_OP_REG?'r':t==X86_OP_IMM?'i':'?';
            }
            *kind += code[0]==0xc4?"/vex3":code[0]==0xc5?"/vex2":code[0]==0x62?"/evex":"/legacy";
            if(code[0]==0x62 && ins[0].size>=6) {
                *kind+="/k"+std::to_string(code[3]&7);
                *kind+="/z"+std::to_string(code[3]>>7);
                *kind+="/ll"+std::to_string((code[3]>>5)&3);
                *kind+="/b"+std::to_string((code[3]>>4)&1);
            }
        }
        ++tests;valid+=ok[0];
        if(ok[0] && (!ins[0].size || size-n[0]!=ins[0].size))throw std::runtime_error("length");
        return ok[0] ? ins[0].size : 1;
    }
};
int main(int argc, char **argv)
{
    if (argc != 3) return 2;
    const size_t page = size_t(sysconf(_SC_PAGESIZE));
    auto *pages = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE,
                                              MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));
    if (pages == MAP_FAILED || mprotect(pages+page,page,PROT_NONE)) return 2;
    using Count = unsigned (*)();
    uint64_t total=0, valid=0, direct=0;
    constexpr uint8_t opcodes[]={0x00,0x18,0x19,0x1c,0x1d,0x1e,0x20,0x21,0x22,0x23,0x24,0x25,0x30,0x31,0x32,0x33,0x34,0x35,0x38,0x39,0x58,0x59,0x5a,0x78,0x79,0xff};
    constexpr uint8_t maps[]={0x82,0xe0,0xe1,0xe2,0xe3};
    constexpr uint8_t sibs[]={0x24,0x88,0x95,0xa4,0x65,0x20,0xa0,0xff};
    constexpr uint8_t flags[]={0x7d,0x8d,0xc0,0xc1,0xc3,0xc5,0xc6,0xd9,0xdd,0xe9,0xed,0xf9,0xfa,0xfd,0xfe};
    for (bool intel : {false,true})
    for (unsigned state=0;state<6;++state) {
        Pair q(argv[1],argv[2],CS_MODE_32,state);
        for (Api *api : {&q.a,&q.b}) {
            api->iter=api->symbol<decltype(api->iter)>("cs_probe_att64");
            if (intel && api->option(api->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_INTEL))
                return 2;
        }
        const auto old_full=q.a.symbol<Count>("cs_probe_full_decodes");
        const auto new_full=q.b.symbol<Count>("cs_probe_full_decodes");
        for (unsigned flag : flags)
            for (unsigned map : maps)
            for (unsigned opcode : opcodes)
                for (unsigned mr=0;mr<256;++mr)
                    for (unsigned addr : sibs) {
                        const unsigned mod=mr>>6, rm=mr&7;
                        const bool sib=mod!=3 && rm==4;
                        const bool absolute=!mod && (sib ? (addr&7)==5 : rm==5);
                        if (!sib && addr!=sibs[0]) continue;
                        const unsigned offset=5+sib;
                        const unsigned width=mod==2 || absolute ? 4 : mod==1;
                        uint8_t b[12]{0xc4,uint8_t(map),uint8_t(flag),uint8_t(opcode),uint8_t(mr),uint8_t(addr)};
                        const unsigned imm=offset+width, end=imm+(map==0xe3 && (opcode==0x19 || opcode==0x38 || opcode==0x39));
                        auto check=[&](unsigned n) {
                            auto *start=pages+page-n;
                            if (n) memcpy(start,b,n);
                            const auto before=q.valid;
                            q.run(start,n,UINT64_C(0xfffffffe));
                            const bool added=old_full() && !new_full();
                            const bool extend = (opcode >= 0x20 && opcode <= 0x25) ||
                                                (opcode >= 0x30 && opcode <= 0x35);
                            const bool abs = opcode >= 0x1c && opcode <= 0x1e;
                            const bool broadcast = opcode == 0x18 || opcode == 0x19 || opcode == 0x58 ||
                                                   opcode == 0x59 || opcode == 0x5a || opcode == 0x78 ||
                                                   opcode == 0x79;
                            const bool permitted = (flag&0x83)==1 &&
                                ((map==0xe2 && (extend || (mod==3 && (abs || broadcast)))) ||
                                 (map==0xe3 && mod==3 && opcode==0x38));
                            if (old_full()!=new_full() && (!added || !intel || !permitted)) {
                                fprintf(stderr,"unexpected PE32 VEX3 route %02x %02x %02x %02x %02x length %u\n",
                                        map,flag,opcode,mr,addr,n);
                                exit(1);
                            }
                            direct+=added && q.valid>before;
                        };
                        for (uint32_t disp : {0u,0x80u,0x7fffffffu,0x80000000u}) {
                            for (unsigned i=0;i<width;++i) b[offset+i]=uint8_t(disp>>(8*i));
                            if (imm != end) b[imm]=uint8_t(disp>>24);
                            check(end);
                        }
                        if ((mr&7)==4 && addr==0x24)
                            for (unsigned n=0;n<end;++n) check(n);
                    }
        total+=q.tests;
        valid+=q.valid;
    }
    if (munmap(pages,2*page)) return 3;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",total,valid,direct);
}
