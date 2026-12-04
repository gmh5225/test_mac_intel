#include <capstone/capstone.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static uint64_t allocations, frees, formats, hook_hash = UINT64_C(14695981039346656037);
static void observe(uint64_t x) { hook_hash=(hook_hash^x)*UINT64_C(1099511628211); }
static void *allocate(size_t n) { ++allocations; observe(n); return malloc(n); }
static void *zero(size_t n,size_t z) { ++allocations; observe(n); observe(z); return calloc(n,z); }
static void *resize(void *x,size_t n) { ++allocations; observe(n); return realloc(x,n); }
static void release(void *x) { ++frees; if(x) observe(29); free(x); }
static int format(char *out,size_t n,const char *f,va_list ap) {
    ++formats; for(const unsigned char *s=(const unsigned char*)f;*s;++s) observe(*s);
    return vsnprintf(out,n,f,ap);
}
static uint64_t now(clockid_t clock) {
    struct timespec t;
    if(clock_gettime(clock,&t)) abort();
    return UINT64_C(1000000000)*(uint64_t)t.tv_sec+(uint64_t)t.tv_nsec;
}
static unsigned tiles(const char *s) {
    unsigned n=0;
    while ((s=strstr(s,"za"))!=NULL) {
        s+=2;
        if (*s<'0'||*s>'9') continue;
        ++s; if(*s>='0'&&*s<='9') ++s;
        if((*s=='h'||*s=='v') && s[1]=='.') ++n;
    }
    return n;
}
struct Summary {uint64_t accepted,rejected,tiles,digest;};
int main(int argc,char **argv) {
    if(argc!=8) return 2;
    const int dump=strcmp(argv[1],"check")==0;
    unsigned mode=(unsigned)atoi(argv[2]),hooks=(unsigned)atoi(argv[3]),reps=(unsigned)atoi(argv[4]),order=(unsigned)atoi(argv[5]);
    FILE *f=fopen(argv[6],"rb");if(!f)return 2;
    if(fseek(f,0,SEEK_END))return 2;
    long len=ftell(f);rewind(f);if(len<=0||len%4) return 2;
    uint8_t *bytes=malloc((size_t)len);if(!bytes||fread(bytes,1,(size_t)len,f)!=(size_t)len)return 2;fclose(f);
    if(order) for(long i=0;i<len;i+=4) {
        uint8_t b=bytes[i];bytes[i]=bytes[i+3];bytes[i+3]=b;b=bytes[i+1];bytes[i+1]=bytes[i+2];bytes[i+2]=b;
    }
    FILE *out=dump?fopen(argv[7],"wb"):NULL;if(dump&&!out)return 2;
    csh h; if(hooks) {
        cs_opt_mem memory={hooks&1?allocate:malloc,hooks&1?zero:calloc,hooks&1?resize:realloc,
                           hooks&1?release:free,hooks&2?format:vsnprintf};
        if(cs_option(0,CS_OPT_MEM,(size_t)&memory)!=CS_ERR_OK) return 2;
    }
    if(cs_open(CS_ARCH_AARCH64,order?CS_MODE_BIG_ENDIAN:CS_MODE_LITTLE_ENDIAN,&h)!=CS_ERR_OK) return 2;
    if(cs_option(h,CS_OPT_DETAIL,mode>=2?(mode==3?CS_OPT_ON|CS_OPT_DETAIL_REAL:CS_OPT_ON):CS_OPT_OFF) ||
       cs_option(h,CS_OPT_TEXT,mode?CS_OPT_ON:CS_OPT_OFF)) return 2;
    cs_insn *i=cs_malloc(h);if(!i)return 2;
    cs_detail *held=i->detail;
    struct Summary z={0};
    uint64_t start=now(CLOCK_MONOTONIC),cpu=now(CLOCK_PROCESS_CPUTIME_ID);
    for(unsigned pass=0;pass<reps;++pass) for(long pos=0;pos<len;pos+=4) {
        unsigned first=dump?0:4;
        for(unsigned span=first;span<=4;++span) {
            const uint8_t *ptr=bytes+pos;size_t size=span;
            uint64_t pc=UINT64_C(0x400000)+(uint64_t)pos;
            if(dump) {
                memset(i,0,sizeof(*i));i->detail=held;
                if(held)memset(held,(uint8_t)(pos/4*29+span*53+1),sizeof(*held));
            }
            bool ok=cs_disasm_iter(h,&ptr,&size,&pc,i);
            if(ok) {
                ++z.accepted;z.digest=z.digest*UINT64_C(1000003)+i->size+i->id;
                if(dump)z.tiles+=tiles(i->op_str);
                if(!dump && mode) {
                    for(const unsigned char *s=(const unsigned char*)i->mnemonic;*s;++s)z.digest=(z.digest^*s)*UINT64_C(1099511628211);
                    for(const unsigned char *s=(const unsigned char*)i->op_str;*s;++s)z.digest=(z.digest^*s)*UINT64_C(1099511628211);
                }
                if(!dump && mode>=2 && i->detail) z.digest+=i->detail->aarch64.op_count;
            } else ++z.rejected;
            if(dump) {
                uint64_t state[]={ok,(uint64_t)(ptr-bytes-pos),size,pc,cs_errno(h),i->detail!=NULL};
                if(fwrite(state,1,sizeof(state),out)!=sizeof(state))return 5;
                cs_detail *observed=i->detail;i->detail=NULL;
                if(fwrite(i,1,sizeof(*i),out)!=sizeof(*i))return 5;
                if(observed && fwrite(observed,1,sizeof(*observed),out)!=sizeof(*observed))return 5;
                i->detail=held;
            }
        }
    }
    cpu=now(CLOCK_PROCESS_CPUTIME_ID)-cpu;uint64_t wall=now(CLOCK_MONOTONIC)-start;
    if(out && fclose(out))return 5;
    i->detail=held;cs_free(i,1);cs_close(&h);free(bytes);
    printf("%" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64 "\n",
            cpu,wall,z.accepted,z.rejected,z.tiles,z.digest,allocations,frees,formats,hook_hash);
    return z.accepted?0:3;
}

