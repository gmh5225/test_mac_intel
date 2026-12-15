#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef uintptr_t Word;
extern int sub_1400010A8(void);
extern void outside(void);
extern void _CxxThrowException(void*,void*);
extern char __ImageBase;
static volatile int input,mode,seen,instantiated,cleaned,failures;
static Word frame;
_Alignas(4096) uint8_t unk_140001000[131072];
#define CHECK(x) do { if(!(x)){printf("check failed at %d mode=%d input=%d\n",__LINE__,mode,input);++failures;} } while(0)
Word sub_140001348(Word p, Word v){
  printf("ctor %d %d\n",mode,(int)v);
  if(v==1)frame=p+4;
  if(v==31)v=(uint32_t)input;
  *(uint32_t*)p=(uint32_t)v;
  return p;
}
Word sub_140001350(Word p,...) {
  int value=*(int*)p;
  printf("cleanup %d\n",value);
  CHECK((!cleaned && value==10 && p==frame-8)||(cleaned==10 && value==1 && p==frame-4));
  cleaned+=value;return 0;
}
Word sub_140001368(Word p){
  CHECK(p==frame-40 && seen==1 && cleaned==10 && !instantiated);
  ++instantiated;
  puts("ctor nested");
  if(mode==1)outside();
  *(Word*)p=(Word)(unk_140001000+0x2008);
  *(int*)(p+8)=11;
  return 0;
}
static void *image(int rva){return &__ImageBase+rva;}
void observe(Word p,Word info){
  printf("throw %d\n",seen);
  int *t=(int*)info;
  int *types=image(t[3]);
  CHECK(types[0]==(seen?2:1));
  for(int i=0;i<types[0];++i){
    int *ct=image(types[1+i]);char *name=(char*)image(ct[1])+16;
    CHECK(strstr(name,seen?(i?"ProbeBase@":"ProbeDerived@"):"ProbeError@")!=0);
    CHECK(ct[5]==(seen?16:4));
  }
  if(!seen){CHECK(p==frame-12 && *(int*)p==input && !cleaned);}
  else {CHECK(p==frame-40 && *(int*)(p+8)==11 && instantiated==1 && cleaned==10);}
  ++seen;_CxxThrowException((void*)p,(void*)info);
  ++failures;
}
int main(void){
 setvbuf(stdout,0,_IONBF,0);
 const int values[]={30,31,32,-1,0,31};
 for(int trial=0;trial<8;++trial)for(int i=0;i<6;++i){
  seen=instantiated=cleaned=0;input=values[i];mode=i==5;
  int result=sub_1400010A8();
  CHECK(result==(mode?-300:input==31?42:-200));
  CHECK(instantiated==(input==31) && seen==(mode?1:input==31?2:1) && cleaned==11);
  if(failures){printf("FAIL result=%d seen=%d clean=%d ctor=%d\n",result,seen,cleaned,instantiated);return 1;}
 }
 puts("NESTED 48 OK");return 0;
}
