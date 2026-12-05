#define main previous_public_records_main
#include "public-records.cpp"
#undef main
#include <array>
struct Record {
    Api &api;
    cs_insn *value;
    cs_detail *storage;
    Record(Api &a):api(a),value(a.symbol<decltype(&cs_malloc)>("cs_malloc")(a.handle)),storage(value?value->detail:nullptr) {
        if(!value) throw std::runtime_error("cs_malloc");
        memset(value,0,sizeof(*value));value->detail=storage;
        if(storage)memset(storage,0,sizeof(*storage));
    }
    ~Record(){api.release(value,1);}
};
int main(int argc,char **argv) {
    if(argc!=7)return 2;
    std::ifstream input(argv[3],std::ios::binary);
    const std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(input)),{});
    if(bytes.empty())return 2;
    unsigned bits=std::stoul(argv[4]);auto mode=bits==32?CS_MODE_32:CS_MODE_64;
    const unsigned opts=std::stoul(argv[5]);uint64_t address=std::stoull(argv[6]),start=address;
    Api before(argv[1],mode),after(argv[2],mode);
    if(before.option(before.handle,CS_OPT_DETAIL,CS_OPT_ON))return 2;
    Record reference(before),reused(after);
    if(!reference.storage||reused.storage)return 3;
    for(Api *a:{&before,&after}){
        if(a->option(a->handle,CS_OPT_DETAIL,(opts&4)?CS_OPT_DETAIL_REAL:CS_OPT_ON)||
           a->option(a->handle,CS_OPT_TEXT,(opts&2)?CS_OPT_OFF:CS_OPT_ON)||
           a->option(a->handle,CS_OPT_SYNTAX,(opts&1)?CS_OPT_SYNTAX_ATT:CS_OPT_SYNTAX_INTEL))return 2;
    }
    size_t left=bytes.size(),good=0,bad=0;const uint8_t *pc=bytes.data();
    while(left){
        const uint8_t *a=pc,*b=pc;size_t n=left,m=left;uint64_t ia=address,ib=address;
        const bool va=before.iter(before.handle,&a,&n,&ia,reference.value);
        const bool vb=after.iter(after.handle,&b,&m,&ib,reused.value);
        const cs_insn &x=*reference.value,&y=*reused.value;
        if(x.detail!=reference.storage||y.detail!=reused.storage||va!=vb||a!=b||n!=m||ia!=ib||before.error(before.handle)!=after.error(after.handle))return 4;
        if(!va){++pc;++address;--left;++bad;continue;}
        if(!x.size||x.id!=y.id||x.size!=y.size||x.address!=y.address||x.alias_id!=y.alias_id||x.is_alias!=y.is_alias||x.illegal!=y.illegal||x.usesAliasDetails!=y.usesAliasDetails||memcmp(x.bytes,y.bytes,x.size)||strcmp(x.mnemonic,y.mnemonic)||strcmp(x.op_str,y.op_str)){
            fprintf(stderr,"record mismatch at offset %zu, option %u; reference %s %s, cache %s %s\n",size_t(pc-bytes.data()),opts,x.mnemonic,x.op_str,y.mnemonic,y.op_str);return 5;
        }
        pc=a;left=n;address=ia;++good;
    }
    if(address-start!=bytes.size())return 6;
    printf("%zu %zu %zu\n",bytes.size(),good,bad);
}
