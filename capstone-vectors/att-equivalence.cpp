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
    Pair(const char *left,const char *right,cs_mode mode,unsigned state):a(left,mode),b(right,mode),backed(state==1 || state==3) {
        for (Api *s : {&a,&b}) {
            if (s->option(s->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT) ||
                s->option(s->handle,CS_OPT_DETAIL,state==0 ? CS_OPT_OFF : state==3 ? CS_OPT_DETAIL_REAL : CS_OPT_ON))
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
int main(int argc,char **argv) {
    if(argc!=3 && argc!=6)return 2;
    uint64_t tests=0,valid=0,hits=0,calls=0,vex_hits=0,vex_calls=0;
    std::map<std::string,uint64_t> misses;
    for(unsigned width:{32u,64u}) {
        if(argc==6 && width!=std::stoul(argv[5]))continue;
        for(unsigned state=0;state<4;++state) {
            Pair q(argv[1],argv[2],width==32?CS_MODE_32:CS_MODE_64,state);
            auto count=q.b.symbol<uint64_t(*)(unsigned)>("att_test_count");
            uint64_t old_calls=count(0),old_hits=count(1),old_vc=count(2),old_vh=count(3);
            if(argc==6) {
                std::ifstream f(argv[3],std::ios::binary),ranges(argv[4]);std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),{});
                size_t start,length;uint64_t ip;
                if(!ranges || bytes.empty())return 2;
                while(ranges>>start>>length>>ip) {
                    if(start>bytes.size()||length>bytes.size()-start)return 4;
                    while(length){
                        std::string kind;auto before=count(1);auto k=q.run(bytes.data()+start,length,ip,state==1?&kind:nullptr);
                        if(!kind.empty() && before==count(1))++misses[kind];
                        start+=k;length-=k;ip+=k;
                    }
                }
                if(!ranges.eof())return 4;
            } else {
                std::array<uint8_t,16> bytes{};
                for(unsigned re=0;re<=(width==64?16u:0u);++re)for(unsigned op=0;op<256;++op) {
                    unsigned at=0;if(re)bytes[at++]=0x3f+re;bytes[at++]=op;
                    for(unsigned j=0;j<4;++j)bytes[at+j]=uint8_t((op+j*81)^re);
                    for(unsigned n=0;n<=at+4;++n)q.run(bytes.data(),n,0xfffffffe);
                }
                for(unsigned rex=0;rex<=(width==64?16u:0u);++rex)for(unsigned op=0;op<256;++op){
                    if(!((op<64&&(op&7)<4)||(op>=0x84&&op<=0x8b)))continue;
                    unsigned at=0;if(rex)bytes[at++]=0x3f+rex;bytes[at++]=op;
                    for(unsigned m=0;m<256;++m){bytes[at]=m;for(unsigned n=0;n<=at+1;++n)q.run(bytes.data(),n,0xfffffff0);}
                }
                for(unsigned prefix:{2u,3u}) {
                    for(unsigned map:{0xe0u,0xe1u,0xe2u,0xe3u,0xe4u,0xffu,0xc1u,0x21u}) {
                        if(prefix==2 && map!=0xe1)continue;
                        for(unsigned flags:{0xf8u,0xf9u,0xfdu,0x79u,0x7du,0x41u,0x01u,0x80u,0x85u,0x7bu}) {
                            bytes[0]=prefix==2?0xc5:0xc4;
                            if(prefix==3)bytes[1]=map;
                            bytes[prefix-1]=flags;
                            for(unsigned op=0;op<256;++op) {
                                bytes[prefix]=op;
                                for(unsigned mr:{0u,0x45u,0x84u,0xc0u,0xc1u,0xc7u,0xc8u,0xd0u,0xd8u,0xe0u,0xe8u,0xf0u,0xf8u,0xffu}) {
                                    bytes[prefix+1]=mr;bytes[prefix+2]=(op^flags^mr)&255;
                                    q.run(bytes.data(),prefix+3,0xfffffffe);
                                    if(mr==0xc1 || mr==0xf0)for(unsigned n=1;n<prefix+3;++n)
                                        q.run(bytes.data(),n,0xfffffffe);
                                }
                            }
                        }
                    }
                }

                auto page=sysconf(_SC_PAGESIZE);
                auto mem=static_cast<uint8_t*>(mmap(nullptr,2*page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));
                if(mem==MAP_FAILED || mprotect(mem+page,page,PROT_NONE))throw std::runtime_error("guard page");
                auto guarded=[&](size_t n){
                    auto *input=mem+page-n;
                    if(n)memcpy(input,bytes.data(),n);
                    q.run(input,n,0xfffffffe);
                };
                for(unsigned re:{0u,0x40u,0x41u,0x42u,0x44u,0x48u,0x4fu}){
                    if(width!=64 && re)continue;
                    for(unsigned op:{0x00u,0x01u,0x02u,0x03u,0x09u,0x13u,0x19u,0x21u,0x2bu,0x31u,0x3bu,0x84u,0x85u,0x88u,0x89u,0x8au,0x8bu,0x8du})
                        for(unsigned m=0;m<192;++m){
                            unsigned mod=m>>6,rm=m&7;
                            for(unsigned sib=0;sib<(rm==4?256u:1u);++sib){
                                unsigned at=0;if(re)bytes[at++]=re;bytes[at++]=op;bytes[at++]=m;if(rm==4)bytes[at++]=sib;
                                unsigned disp=mod==1?1:mod==2||(!mod&&(rm==5||(rm==4&&(sib&7)==5)))?4:0;
                                uint32_t value=0x80000000u^(0x9e3779b9u*(sib+m));
                                if((sib&15)==0)value=0;
                                if((sib&15)==1)value=0x80000000;
                                if((sib&15)==2)value=0xffffffff;
                                for(unsigned j=0;j<disp;++j)bytes[at+j]=uint8_t(value>>(8*j));
                                guarded(at+disp);
                                if(sib==0||sib==0x24||sib==0xff)for(unsigned n=0;n<at+disp;++n)guarded(n);
                            }
                        }
                }
                if(state==1)for(unsigned prefix:{2u,3u}) {
                    for(unsigned rxb:{0u,1u,2u,4u,7u}) {
                        if(prefix==2 && (rxb&3))continue;
                        for(unsigned lane=0;lane<8;++lane) {
                            for(unsigned op:{0x10u,0x11u,0x28u,0x29u,0x6fu,0x7fu,0xfdu,0xfeu}) {
                                bytes[0]=prefix==2?0xc5:0xc4;
                                if(prefix==3)bytes[1]=((~rxb&7)<<5)|1;
                                bytes[prefix-1]=(prefix==2&&!(rxb&4)?0x80:0)|0x78|lane;
                                for(unsigned mr=0;mr<256;++mr) {
                                    bytes[prefix]=op;bytes[prefix+1]=mr;
                                    unsigned mod=mr>>6,rm=mr&7;bool sib=mod!=3&&rm==4;
                                    for(unsigned ix=0;ix<(sib?256u:1u);++ix) {
                                        unsigned at=prefix+2;if(sib)bytes[at++]=ix;
                                        unsigned disp=mod==1?1:mod==2||(!mod&&(rm==5||(sib&&(ix&7)==5)))?4:0;
                                        uint32_t v=(ix&15)==0?0:(ix&15)==1?0x80000000:0x9e3779b9u*(ix+mr+1);
                                        for(unsigned j=0;j<disp;++j)bytes[at+j]=uint8_t(v>>(j*8));
                                        guarded(at+disp);
                                        if(!ix||ix==0x24||ix==0xff)for(unsigned n=0;n<at+disp;++n)guarded(n);
                                    }
                                }
                            }
                        }
                    }
                }
                for(unsigned re=0;re<=(width==64?16u:0u);++re) for(unsigned op:{0x81u,0x83u}) {
                    unsigned at=0;if(re)bytes[at++]=0x3f+re;
                    bytes[at++]=op;unsigned n=op==0x83?1:4;
                    for(unsigned mr=0;mr<256;++mr){
                        bytes[at]=mr;
                        for(uint32_t val:{0u,1u,9u,10u,127u,128u,255u,0x7fffffffu,0x80000000u,0xffffffffu,0x852a24f4u}){
                            for(unsigned i=0;i<n;++i)bytes[at+i+1]=val>>(8*i);
                            guarded(at+n+1);
                            if(val==0xffffffffu)for(unsigned i=0;i<at+n+1;++i)guarded(i);
                        }
                    }
                }
                if(width==64)for(unsigned ext=0;ext<16;++ext) {
                    for(unsigned prefix:{0x7cu,0xfdu,0x7du,0x7eu,0x7fu,0xffu})for(unsigned ll=0;ll<4;++ll)
                        for(unsigned op:{0x10u,0x11u,0x28u,0x29u,0x6fu,0x7fu}){
                            bytes[0]=0x62;bytes[1]=0xf1^(ext<<4);bytes[2]=prefix;bytes[3]=8|(ll<<5);bytes[4]=op;
                            for(unsigned mr=0;mr<256;++mr){
                                unsigned mod=mr>>6,rm=mr&7;bool sib=mod!=3&&rm==4;
                                for(unsigned ix:{0u,0x24u,0x58u,0x7du,0xffu}){
                                    if(!sib && ix)continue;
                                    unsigned at=6;bytes[5]=mr;if(sib)bytes[at++]=ix;
                                    unsigned disp=mod==1?1:mod==2||(!mod&&(rm==5||(sib&&(ix&7)==5)))?4:0;
                                    uint32_t v=ix==0?0x80u:0x9e3779b9u*(ix+mr+1);
                                    for(unsigned j=0;j<disp;++j)bytes[at+j]=v>>(8*j);
                                    guarded(at+disp);
                                    if(!ext&&!ll)for(unsigned n=0;n<at+disp;++n)guarded(n);
                                }
                            }
                        }
                }
                for(unsigned re=0;re<=(width==64?16u:0u);++re) {
                    for(unsigned op:{0x68u,0x6au,0xb8u,0xb9u,0xbau,0xbbu,0xbcu,0xbdu,0xbeu,0xbfu}) {
                        for(uint32_t v:{0u,9u,10u,127u,128u,255u,0x7fffffffu,0x80000000u,0xffffffffu}){
                            unsigned at=0;if(re)bytes[at++]=0x3f+re;
                            bytes[at++]=op;
                            unsigned sz=op==0x6a?1:op>=0xb8&&re>=9?8:4;
                            for(unsigned j=0;j<sz;++j)bytes[at+j]=j<4?(v>>(8*j)):0x5a;
                            for(unsigned n=0;n<=at+sz;++n)guarded(n);
                        }
                    }
                    for(unsigned op:{0x10u,0x11u,0x28u,0x29u,0x54u,0x57u,0x58u,0x59u,0x5cu,0x5eu}) {
                        for(unsigned mr=0;mr<256;++mr){
                            unsigned m=mr>>6,rm=mr&7;bool sib=m<3&&rm==4;
                            for(unsigned ix:{0u,0x24u,0x58u,0x7du,0xffu}) {
                                if(!sib&&ix)continue;
                                unsigned at=0;if(re)bytes[at++]=0x3f+re;
                                bytes[at++]=0x0f;bytes[at++]=op;bytes[at++]=mr;if(sib)bytes[at++]=ix;
                                unsigned sz=m==1?1:m==2||(!m&&(rm==5||(sib&&(ix&7)==5)))?4:0;
                                uint32_t v=ix==0?0x80u:0xffffffffu^(0x9e3779b9u*(mr+ix+1));
                                for(unsigned j=0;j<sz;++j)bytes[at+j]=v>>(8*j);
                                guarded(at+sz);
                                if(!re||ix==0x24)for(unsigned n=0;n<at+sz;++n)guarded(n);
                            }
                        }
                    }
                }
                for(unsigned re=0;re<=(width==64?16u:0u);++re)
                    for(unsigned op=0;op<256;++op){
                        unsigned at=0;bytes[at++]=0x66;if(re)bytes[at++]=0x3f+re;bytes[at++]=0x0f;bytes[at++]=op;
                        for(unsigned m=0;m<256;++m){bytes[at]=m;guarded(at+1);if(m==0xc0)for(unsigned n=0;n<=at;++n)guarded(n);}
                    }
                if(width==64)for(unsigned map=1;map<=3;++map)for(unsigned wp=0;wp<8;++wp)
                    for(unsigned ll=0;ll<4;++ll)for(unsigned op=0;op<256;++op)
                        for(unsigned ex:{0u,5u,10u,15u})for(unsigned vn:{0u,15u,16u,31u}){
                            bytes[0]=0x62;bytes[1]=(0xf0^(ex<<4))|map;bytes[2]=((wp&4)<<5)|(((~vn)&15)<<3)|4|(wp&3);
                            bytes[3]=(ll<<5)|((vn&16)?0:8);bytes[4]=op;bytes[5]=(ex&1)?0xfe:0xc1;bytes[6]=op^vn;
                            guarded(7);if(!vn&&!ex){guarded(6);bytes[3]|=1;guarded(7);bytes[3]^=0x91;guarded(7);}
                        }
                for(unsigned copies=0;copies<14;++copies)for(unsigned cs=0;cs<2;++cs)
                    for(unsigned mr : {0u,0x40u,0x44u,0x80u,0x84u,0x85u}){
                        unsigned at=0;while(at<copies)bytes[at++]=0x66;if(cs)bytes[at++]=0x2e;
                        if(at+3>15)continue;
                        bytes[at++]=0x0f;bytes[at++]=0x1f;bytes[at++]=mr;
                        while(at<16)bytes[at++]=0;
                        for(unsigned n=0;n<=16;++n)guarded(n);
                    }
                if(width==64) for(unsigned map=1;map<=3;++map)for(unsigned wp=0;wp<8;++wp)
                    for(unsigned rc=0;rc<4;++rc)for(unsigned op=0;op<256;++op)
                        for(unsigned ex:{0u,5u,10u,15u})for(unsigned vn:{0u,15u,16u,31u}){
                            bytes[0]=0x62;bytes[1]=(0xf0^(ex<<4))|map;
                            bytes[2]=((wp&4)<<5)|(((~vn)&15)<<3)|4|(wp&3);
                            bytes[3]=0x10|(rc<<5)|((vn&16)?0:8);bytes[4]=op;bytes[5]=(ex&1)?0xfe:0xc1;bytes[6]=op^vn;
                            guarded(7);if(!vn&&!ex){guarded(6);guarded(5);bytes[3]|=1;guarded(7);bytes[3]^=0x80;guarded(7);}
                        }
                for (unsigned prefix : {0xc4u, 0xc5u}) for (unsigned flags=0; flags<256; ++flags) {
                    for (unsigned following : {0u, 0x24u, 0x77u, 0xc0u, 0xffu}) {
                        bytes={}; bytes[0]=prefix; bytes[1]=flags; bytes[2]=0x77; bytes[3]=following; bytes[4]=0x77; bytes[5]=0xc1;
                        for(unsigned length=0;length<=7;++length)guarded(length);
                    }
                }
                for(unsigned re : {0u,0x40u,0x42u,0x48u,0x4fu}) {
                    if (re && width!=64)continue;
                    for(unsigned rm=0;rm<256;++rm)for(unsigned sib : {0u,0x24u,0x25u,0x7fu,0xffu}) {
                        unsigned n=0;bytes={};if(re)bytes[n++]=re;bytes[n++]=0xff;bytes[n++]=rm;
                        if((rm&7)==4)bytes[n++]=sib;
                        bytes[n++]=0x80;bytes[n++]=0;bytes[n++]=0xff;bytes[n++]=0x7f;
                        for(unsigned len=0;len<=n;++len)guarded(len);
                    }
                }
                for(unsigned re : {0u,0x40u,0x41u,0x44u,0x48u,0x4fu}) {
                    if (re && width!=64)continue;
                    for(unsigned op : {0x63u,0xb6u,0xb7u,0xbeu,0xbfu,0xb5u,0xb8u})for(unsigned mr=0;mr<256;++mr) {
                        unsigned n=0;bytes={};if(re)bytes[n++]=re;if(op!=0x63)bytes[n++]=0x0f;
                        bytes[n++]=op;bytes[n++]=mr;bytes[n++]=0x24;bytes[n++]=0x80;bytes[n++]=0xff;bytes[n++]=0;bytes[n++]=0x7f;
                        for(unsigned len=0;len<=n;++len)guarded(len);
                    }
                }
                if(munmap(mem,2*page))throw std::runtime_error("guard cleanup");

                for(unsigned op=0;op<256;++op){
                    if(!((op>=0x70&&op<=0x8f)||(op>=0xe0&&op<=0xeb)))continue;
                    unsigned at=0;if(op>=0x80&&op<=0x8f)bytes[at++]=0x0f;bytes[at++]=op;
                    for(uint32_t disp:{0u,1u,9u,10u,0x7fu,0x80u,0x7fffffffu,0x80000000u,UINT32_MAX}){
                        for(unsigned j=0;j<4;++j)bytes[at+j]=uint8_t(disp>>(8*j));
                        for(uint64_t addr:{0ULL,8ULL,0xfffeULL,0xfffffffeULL,0x100000002ULL,0xfffffffffffffffeULL})
                            for(unsigned n=0;n<=at+4;++n)q.run(bytes.data(),n,addr);
                    }
                }
            }
            if(state==2 && count(0)!=old_calls)throw std::runtime_error("unbacked cache reached fixed record");
            vex_hits+=count(3)-old_vh;vex_calls+=count(2)-old_vc;hits+=count(1)-old_hits;calls+=count(0)-old_calls;tests+=q.tests;valid+=q.valid;
        }
    }
    if(argc==6) {
        std::ofstream file("att-misses.tsv");
        for(const auto &r:misses)file<<r.first<<"\t"<<r.second<<"\n";
        if(!file)return 6;
    }
    if(!tests || !valid || !hits || hits>calls)return 7;
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",tests,valid,calls,hits,vex_calls,vex_hits);
}

