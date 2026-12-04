#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <execinfo.h>
#include <inttypes.h>
#include <link.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

enum { depth=5, max_formats=2048, fmt_size=128 };
struct bucket {
    uintptr_t pc[depth];
    char fmt[fmt_size];
    unsigned long calls, truncated, errors;
    unsigned long long produced;
};
static struct bucket table[max_formats];
static size_t used;
static int timing, edges;
static uintptr_t lo, hi;
static clock_t (*realclock)(void);
static int (*realformat)(char *,size_t,const char *,va_list);
static int (*realchecked)(char *,size_t,int,size_t,const char *,va_list);
static _Thread_local int active;

static int executable(struct dl_phdr_info *info,size_t size,void *ctx) {
    (void)size; (void)ctx;
    if (info->dlpi_name && *info->dlpi_name) return 0;
    for (unsigned i=0;i<info->dlpi_phnum;++i) {
        const ElfW(Phdr) *ph=&info->dlpi_phdr[i];
        if (ph->p_type==PT_LOAD && (ph->p_flags&PF_X)) {
            if (hi) _exit(81);
            lo=info->dlpi_addr+ph->p_vaddr;
            hi=lo+ph->p_memsz;
        }
    }
    return 1;
}
__attribute__((constructor)) static void start(void) {
    realclock=dlsym(RTLD_NEXT,"clock");
    realformat=dlsym(RTLD_NEXT,"vsnprintf");
    realchecked=dlsym(RTLD_NEXT,"__vsnprintf_chk");
    dl_iterate_phdr(executable,NULL);
    if (!realclock||!realformat||!realchecked||!hi) _exit(82);
}
clock_t clock(void) {
    if (!realclock) _exit(83);
    clock_t val=realclock();
    if (++edges>2) _exit(84);
    timing=edges==1;
    return val;
}
static struct bucket *owner(const char *fmt) {
    void *frames[16];
    uintptr_t application[depth]={0};
    int n=backtrace(frames,16), j=0;
    for (int i=0;i<n && j<depth;i++) {
        uintptr_t pc=(uintptr_t)frames[i]-1;
        if (pc>=lo && pc<hi) application[j++]=pc;
    }
    if (!j) _exit(85);
    for (size_t i=0;i<used;i++)
        if (!memcmp(table[i].pc,application,sizeof(application)) && !strcmp(table[i].fmt,fmt)) return &table[i];
    if (used==max_formats || strlen(fmt)>=fmt_size) _exit(86);
    struct bucket *b=&table[used++];
    memcpy(b->pc,application,sizeof(application));strcpy(b->fmt,fmt);
    return b;
}
static int record(char *dst,size_t n,int flag,size_t known,const char *fmt,va_list ap,int checked) {
    if (!timing || active)
        return checked ? realchecked(dst,n,flag,known,fmt,ap) : realformat(dst,n,fmt,ap);
    int saved=errno;
    active=1;
    struct bucket *row=owner(fmt);
    errno=saved;
    int rc=checked ? realchecked(dst,n,flag,known,fmt,ap) : realformat(dst,n,fmt,ap);
    row->calls++;
    if (rc<0) row->errors++; else {row->produced+=(unsigned)rc;row->truncated+=(size_t)rc>=n;}
    active=0;
    return rc;
}
int vsnprintf(char *dst,size_t n,const char *fmt,va_list ap) {
    if (!realformat) _exit(87);
    return record(dst,n,0,0,fmt,ap,0);
}
int __vsnprintf_chk(char *dst,size_t n,int flag,size_t len,const char *fmt,va_list ap) {
    if (!realchecked) _exit(88);
    return record(dst,n,flag,len,fmt,ap,1);
}
__attribute__((destructor)) static void finish(void) {
    const char *path=getenv("DECODER_FORMAT_RESULTS");
    if (!path || edges!=2) _exit(89);
    FILE *f=fopen(path,"w");
    if (!f) _exit(90);
    for (size_t i=0;i<used;i++) {
        struct bucket *b=&table[i];
        for (const unsigned char *s=(const unsigned char *)b->fmt;*s;s++) fprintf(f,"%02x",*s);
        fprintf(f,"\t%lu\t%llu\t%lu\t%lu",b->calls,b->produced,b->truncated,b->errors);
        for (int j=0;j<depth && b->pc[j];j++) fprintf(f,"\t%" PRIxPTR,b->pc[j]);
        fputc('\n',f);
    }
    if (fclose(f)) _exit(91);
}
