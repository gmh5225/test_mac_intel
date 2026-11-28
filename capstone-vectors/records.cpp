#include "arch/X86/X86ScanAdapter.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <vector>

int main(int argc, char **argv) {
    if (argc != 4) return 1;
    const unsigned bits = std::strtoul(argv[1], nullptr, 10);
    std::ifstream in(argv[2], std::ios::binary), ranges(argv[3]);
    const std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(in), {}};
    if (bytes.empty() || !ranges) return 2;
    uint64_t valid[2]{}, invalid[2]{};
    csh handles[2]{};
    for (auto &h : handles)
        if (cs_open(CS_ARCH_X86, bits == 32 ? CS_MODE_32 : CS_MODE_64, &h)) return 3;
    for (unsigned detail = 0; detail < 2; ++detail) {
        cs_insn *records[2]{};
        for (int i = 0; i < 2; ++i) {
            if (cs_option(handles[i], CS_OPT_DETAIL, detail ? CS_OPT_ON : CS_OPT_OFF)) return 4;
            records[i] = cs_malloc(handles[i]);
            if (!records[i]) return 5;
        }
        ranges.clear(); ranges.seekg(0);
        size_t begin, length; uint64_t start;
        while (ranges >> begin >> length >> start) {
            if (!length || begin > bytes.size() || length > bytes.size() - begin) return 6;
            const uint8_t *cursor[2]{bytes.data() + begin, bytes.data() + begin};
            size_t left[2]{length, length};
            uint64_t ip[2]{start, start};
            while (left[0]) {
                const uint64_t here = ip[0];
                auto prep = [](cs_insn *insn) {
                    cs_detail *d=insn->detail;
                    std::memset(insn, 0xa5, sizeof(*insn)); insn->detail=d;
                    insn->is_alias=insn->usesAliasDetails=insn->illegal=false;
                    if (d) std::memset(d, 0xb6, sizeof(*d));
                };
                for (auto *rec : records) prep(rec);
                bool a=cs_disasm_iter(handles[0], &cursor[0], &left[0], &ip[0], records[0]);
                bool b=X86_disasmIterText(handles[1], &cursor[1], &left[1], &ip[1], records[1]);
                if (a!=b || cursor[0]!=cursor[1] || ip[0]!=ip[1] || left[0]!=left[1]) {
                    std::fprintf(stderr,"cursor mismatch %llx\n",(unsigned long long)here);return 7;
                }
                if (!a) {
                    for(int i=0;i<2;++i){++cursor[i];--left[i];++ip[i];}
                    ++invalid[detail];continue;
                }
                cs_detail *d[2]{records[0]->detail, records[1]->detail};
                records[0]->detail=records[1]->detail=nullptr;
                const cs_insn &x=*records[0], &y=*records[1];
                const uint8_t *xp=(const uint8_t*)&x,*yp=(const uint8_t*)&y;
                size_t at=std::mismatch(xp,xp+sizeof(x),yp).first-xp;
                records[0]->detail=d[0];records[1]->detail=d[1];
                if (at!=sizeof(x)) {
                    std::fprintf(stderr,"record mismatch %llx byte %zu %s %s, %s %s\n",(unsigned long long)here,at,x.mnemonic,x.op_str,y.mnemonic,y.op_str);return 8;
                }
                if (detail) {
                    xp=(const uint8_t*)records[0]->detail;yp=(const uint8_t*)records[1]->detail;
                    at=std::mismatch(xp,xp+sizeof(cs_detail),yp).first-xp;
                    if (at!=sizeof(cs_detail)) {
                        std::fprintf(stderr,"detail mismatch %llx byte %zu %u %u %s %s\n",(unsigned long long)here,at,xp[at],yp[at],x.mnemonic,x.op_str);return 9;
                    }
                    cs_regs read[2]{}, written[2]{};uint8_t nr[2]{},nw[2]{};
                    for(int i=0;i<2;++i)
                        if(cs_regs_access(handles[i],records[i],read[i],&nr[i],written[i],&nw[i]))return 10;
                    if(nr[0]!=nr[1] || nw[0]!=nw[1] ||
                       !std::equal(read[0],read[0]+nr[0],read[1]) ||
                       !std::equal(written[0],written[0]+nw[0],written[1]))return 11;
                }
                ++valid[detail];
            }
        }
        for(auto *rec:records)cs_free(rec,1);
    }
    for(auto &h:handles)cs_close(&h);
    for(int i=0;i<2;++i)std::printf("%llu %llu\n",(unsigned long long)valid[i],(unsigned long long)invalid[i]);
}

