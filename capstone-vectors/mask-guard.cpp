#define main original_main
#include "compare.cpp"
#undef main
int main(int argc, char **argv) {
    if (argc != 4) return 2;
    Api base(argv[1]), candidate(argv[2]);
    const bool fixed = std::atoi(argv[3]) != 0;
    auto baseline = fixed ? base.next : base.sym<decltype(base.next)>("cs_disasm_iter");
    auto trial = fixed ? candidate.next : candidate.sym<decltype(candidate.next)>("cs_disasm_iter");
    size_t page = sysconf(_SC_PAGESIZE);
    auto *buf = static_cast<uint8_t *>(mmap(nullptr,page*2,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0));
    check(buf != MAP_FAILED && !mprotect(buf+page,page,PROT_NONE),"guard page");
    uint64_t count=0,accepted=0,mask_records=0;
    for (auto bits : {CS_MODE_16,CS_MODE_32,CS_MODE_64}) {
      Session a(base,CS_ARCH_X86,bits), b(candidate,CS_ARCH_X86,bits);
      for (unsigned config=0;config<5;++config) {
        bool details=config!=0;
        for(auto *s:{&a,&b}) {
          s->set(CS_OPT_DETAIL,details?CS_OPT_ON:CS_OPT_OFF);
          s->set(CS_OPT_TEXT,config==4?CS_OPT_OFF:CS_OPT_ON);
          s->set(CS_OPT_SYNTAX,config==2?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL);
          s->set(CS_OPT_UNSIGNED,config==3?CS_OPT_ON:CS_OPT_OFF);
        }
        struct Vex { uint8_t lead, ext, flags; };
        const Vex forms[] = {
          {0xc5,0,0xf8},{0xc5,0,0xf9},{0xc5,0,0xfa},{0xc5,0,0xfb},{0xc5,0,0x79},
          {0xc5,0,0x7a},{0xc5,0,0xe9},{0xc5,0,0xfc},{0xc4,0xe1,0x78},{0xc4,0xe1,0x79},
          {0xc4,0xc1,0xf8},{0xc4,0x81,0xf9},{0xc4,0x41,0x79},{0xc4,0x61,0x7a},
          {0xc4,0xa1,0x7b},{0xc4,0xe1,0x7a},{0xc4,0xe1,0x7d},{0xc4,0xe2,0x79},
          {0xc4,0xe3,0x79},{0xc4,0x01,0xfb} };
        for (const auto &v:forms)
        for (unsigned op:{0x90U,0x91U,0x6eU,0x7eU,0x10U,0x11U,0x28U})
        for (unsigned sib=0;sib<256;++sib) for(unsigned mod=0;mod<4;++mod) {
          unsigned p=v.lead==0xc5?2:3;
          uint8_t code[15]={};code[0]=v.lead;code[1]=v.ext;code[p-1]=v.flags;
          code[p]=op;
          const unsigned mr=(mod<<6)|(((sib+op+v.ext)&7)<<3)|4;
          code[p+1]=mr;code[p+2]=sib;
          for(unsigned j=p+3;j<15;++j)code[j]=uint8_t(j*43+sib*31);
          unsigned full=p+2+(mod!=3)+(mod==1?1:mod==2 || (mod==0 && (sib&7)==5)?4:0);
          unsigned tail=(sib+op+v.flags+mod)%(full+1);
          for(unsigned len : { tail==full?15U:tail,full }) {
            auto *input=buf+page-len;std::memcpy(input,code,len);
            const uint8_t *x=input,*y=input;size_t nx=len,ny=len;uint64_t ip=UINT64_MAX-2,pc=ip;
            cs_insn left,right;cs_detail dl,dr;
            std::memset(&left,0xa5,sizeof(left));left.illegal=left.is_alias=left.usesAliasDetails=false;
            std::memcpy(&right,&left,sizeof(left));std::memset(&dl,0x61,sizeof(dl));std::memcpy(&dr,&dl,sizeof(dl));
            left.detail=details?&dl:nullptr;right.detail=details?&dr:nullptr;
            bool u=baseline(a.h,&x,&nx,&ip,&left),v=trial(b.h,&y,&ny,&pc,&right);
            check(left.detail==(details?&dl:nullptr)&&right.detail==(details?&dr:nullptr),"detail pointers");
            left.detail=right.detail=nullptr;
            if (u!=v || x!=y || nx!=ny || ip!=pc || base.error(a.h)!=candidate.error(b.h) ||
                std::memcmp(&left,&right,sizeof(left)) || std::memcmp(&dl,&dr,sizeof(dl))) {
              std::fprintf(stderr,"mode=%u cfg=%u extent=%u bytes=%02x %02x %02x %02x %02x records %u/%u [%s %s] [%s %s]",bits,config,len,code[0],code[1],code[2],code[3],code[4],left.id,right.id,left.mnemonic,left.op_str,right.mnemonic,right.op_str);
              const uint8_t *lb=(const uint8_t*)&dl,*rb=(const uint8_t*)&dr;
              for(unsigned n=0;n<sizeof(dl);++n)if(lb[n]!=rb[n]){std::fprintf(stderr," detail@%u=%u/%u",n,lb[n],rb[n]);break;}
              for(unsigned n=0;n<sizeof(left);++n)if(((const uint8_t*)&left)[n]!=((const uint8_t*)&right)[n]){std::fprintf(stderr," insn@%u",n);break;}
              std::fputc('\n',stderr);return 7;
            }
            ++count;accepted+=u;mask_records+=u && ((left.id>=X86_INS_KMOVB && left.id<=X86_INS_KMOVW) || left.id==X86_INS_VMOVSD || left.id==X86_INS_VMOVSS || left.id==X86_INS_VMOVD);
          }
        }
      }
    }
    std::printf("%" PRIu64 " %" PRIu64 " %" PRIu64 "\n",count,accepted,mask_records);
}

