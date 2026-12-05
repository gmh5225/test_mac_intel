#define main existing_domain
#include "public-verify.cpp"
#undef main
int main(int argc, char **argv) {
 if(argc!=3)return 2;
 API before(argv[1]), candidate(argv[2]);unsigned page=sysconf(_SC_PAGESIZE);
 auto *mem=(uint8_t*)mmap(nullptr,page*2,PROT_READ|PROT_WRITE,MAP_ANON|MAP_PRIVATE,-1,0);
 if(mem==MAP_FAILED||mprotect(mem+page,page,PROT_NONE))return 3;
 for(cs_mode mode:{CS_MODE_32,CS_MODE_64})for(bool skip:{false,true}) {
  Machine a(before,mode,false,false,skip),b(candidate,mode,false,false,skip);
  for(unsigned op=0;op<256;++op)for(unsigned prefix=0;prefix<256;++prefix)for(unsigned kind=0;kind<3;++kind) {
   uint8_t x[15];for(auto &c:x)c=(uint8_t)random_word();x[0]=kind==0?0xc5:kind==1?0xc4:0x62;
   if(kind==0){x[1]=(uint8_t)prefix;x[2]=(uint8_t)op;}
   else if(kind==1){x[1]=(uint8_t)((x[1]&0xe0)|(prefix%5));x[2]=(uint8_t)prefix;x[3]=(uint8_t)op;}
   else{x[1]=(uint8_t)((x[1]&0xf0)|(prefix%8));x[2]=(uint8_t)prefix;x[4]=(uint8_t)op;}
   compare(a,b,x,15,false);unsigned n=random_word()%16;auto *end=mem+page-n;
   std::memcpy(end,x,n);compare(a,b,end,n,false);
  }
 }
 munmap(mem,page*2);std::printf("%llu\n",(unsigned long long)verified);
}
