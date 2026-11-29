#include <capstone/capstone.h>
#include "arch/X86/X86ScanAdapter.h"
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>
#include <string>

extern "C" unsigned long long observed_text_splits;
extern "C" bool probe32(csh,const uint8_t *,size_t,cs_insn *,uint16_t *,unsigned *);
extern "C" bool probe64(csh,const uint8_t *,size_t,cs_insn *,uint16_t *,unsigned *);

int main(int argc,char **argv) {
	if (argc!=6)return 1;
	const bool wide=std::stoi(argv[1])==64, detail=std::stoi(argv[2])==2;
	std::ifstream bin(argv[3],std::ios::binary),spans(argv[4]);std::ofstream labels(argv[5]);
	std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(bin),{}};
	csh original,probe;
	for(auto h:{&original,&probe}) {
		if(cs_open(CS_ARCH_X86,wide?CS_MODE_64:CS_MODE_32,h) ||
		   cs_option(*h,CS_OPT_DETAIL,detail?CS_OPT_ON:CS_OPT_OFF))return 2;
	}
	cs_insn *op=cs_malloc(original);if(!op)return 3;
	size_t start,length;uint64_t pc;
	while(spans>>start>>length>>pc){
		if(start>bytes.size()||length>bytes.size()-start)return 4;
		auto p=(const uint8_t*)bytes.data()+start;size_t n=length;
		while(n){
			const auto *input=p;const size_t available=n;const uint64_t address=pc;
			auto before=observed_text_splits;
			if(!X86_disasmIterText(original,&p,&n,&pc,op)){labels<<address<<" 0 0 I -\n";++p;--n;++pc;continue;}
			const bool generic=observed_text_splits!=before;
			cs_insn a{};cs_detail d{};a.address=address;a.detail=detail?&d:nullptr;uint16_t sz=0;
			unsigned kind=3; bool fast=(wide?probe64:probe32)(probe,input,available,&a,&sz,&kind);
			if(observed_text_splits-before>1 || (fast && (generic || sz!=op->size || a.id!=op->id ||
			    std::memcmp(a.bytes,op->bytes,sz) || std::strcmp(a.mnemonic,op->mnemonic) || std::strcmp(a.op_str,op->op_str) ||
			    (detail && std::memcmp(&d,op->detail,offsetof(cs_detail,x86)+sizeof(cs_x86))))))return 5;
			labels<<address<<' '<<op->size<<' '<<op->id<<' '<<(fast?'P':generic?'G':'S')<<kind<<' '<<op->mnemonic<<'\n';
		}
	}
	cs_free(op,1);cs_close(&original);cs_close(&probe);return !(spans.eof()&&labels.good());
}

