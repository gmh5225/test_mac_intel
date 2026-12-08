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
    uint64_t tests=0,valid=0,register_cases=0;
    bool backed=false;
    decltype(&cs_regs_access) accesses[2];
    bool detail=false;
    Pair(const char *left,const char *right,cs_mode mode,unsigned state, bool fast, const cs_opt_mem *memory=nullptr):a(left,mode,memory),b(right,mode,memory),backed(state==1 || state==3 || state==4) {
        accesses[0] = a.symbol<decltype(&cs_regs_access)>("cs_regs_access");
        accesses[1] = b.symbol<decltype(&cs_regs_access)>("cs_regs_access");
        detail=backed && state!=4;
        if (fast) {
            a.iter = a.symbol<decltype(a.iter)>("cs_probe_amd64");
            b.iter = b.symbol<decltype(b.iter)>("cs_probe_amd64");
        }
        a.iter = a.symbol<decltype(a.iter)>("cs_probe_scan_public");
        b.iter = b.symbol<decltype(b.iter)>("cs_probe_scan_public");
        for (Api *s : {&a,&b}) {
            if (s->option(s->handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_INTEL) ||
                s->option(s->handle,CS_OPT_DETAIL,(state==0 || state==4) ? CS_OPT_OFF : (state==3 || state==5) ? CS_OPT_DETAIL_REAL : CS_OPT_ON))
                throw std::runtime_error("option");
        }
    }
    size_t run(const uint8_t *code,size_t size,uint64_t ip) {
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
        if (detail && ok[0] && (++register_cases & 7) == 0) {
            cs_regs reads[2], writes[2];
            memset(reads,0xa5,sizeof(reads));
            memset(writes,0x5a,sizeof(writes));
            uint8_t nr[2]={0,0}, nw[2]={0,0};
            cs_err status[2];
            for (unsigned i=0;i<2;i++) {
                ins[i].detail=&det[i];
                status[i]=accesses[i]((i ? b : a).handle,&ins[i],reads[i],&nr[i],writes[i],&nw[i]);
            }
            if(status[0]!=status[1] || nr[0]!=nr[1] || nw[0]!=nw[1] ||
                memcmp(reads[0],reads[1],sizeof(cs_regs)) || memcmp(writes[0],writes[1],sizeof(cs_regs)))
                throw std::runtime_error("ordered register access mismatch");
        }
        ++tests;valid+=ok[0];
        if(ok[0] && (!ins[0].size || size-n[0]!=ins[0].size))throw std::runtime_error("length");
        return ok[0] ? ins[0].size : 1;
    }
};
