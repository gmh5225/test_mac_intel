#include <fstream>
#include <iterator>
#include <vector>
int main(int argc,char **argv) {
    if(argc!=5)return 1;
    API a(argv[1]),b(argv[2]);
    std::ifstream input(argv[3],std::ios::binary);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(input),{}};
    if(bytes.empty()||bytes.size()%4)return 2;
    uint64_t start=std::strtoull(argv[4],nullptr,10);
    for(unsigned i=0;i<6;++i) {
        bool detail=i>=2,text=i!=0 && i!=4;
        unsigned opt=detail?CS_OPT_ON | (i==3?CS_OPT_DETAIL_REAL:i==5?CS_OPT_DETAIL_ALIAS:0):CS_OPT_OFF;
        Machine x(a,CS_MODE_APPLE_PROPRIETARY,text,opt,false),y(b,CS_MODE_APPLE_PROPRIETARY,text,opt,false);
        size_t accepted=0,rejected=0;
        for(size_t p=0;p<bytes.size();p+=4) {
            random_word();
            if(compare(x,y,bytes.data()+p,4,detail,start+p))++accepted;else ++rejected;
        }
        std::printf("%zu %zu\n",accepted,rejected);
    }
}
