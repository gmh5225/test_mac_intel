#include <capstone/capstone.h>
#include <chrono>
#include <cstdint>
#include <ctime>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

struct Span { size_t offset, length; uint64_t address; };
struct Counts { uint64_t valid=0, rejected=0, hash=0; };

int main(int argc, char **argv)
{
    if (argc != 6) return 2;
    const auto bits=std::stoul(argv[3]);
    const auto detail=std::stoul(argv[4]);
    const auto reps=std::stoul(argv[5]);
    if ((bits!=32 && bits!=64) || detail>1 || !reps) return 2;
    std::ifstream binary(argv[1],std::ios::binary), index(argv[2]);
    std::vector<uint8_t> bytes{std::istreambuf_iterator<char>(binary),{}};
    std::vector<Span> spans;
    for (Span row{}; index>>row.offset>>row.length>>row.address;) {
        if (!row.length || row.offset>bytes.size() || row.length>bytes.size()-row.offset)
            return 2;
        spans.push_back(row);
    }
    if (!index.eof() || spans.empty()) return 2;
    csh handle;
    if (cs_open(CS_ARCH_X86,bits==32 ? CS_MODE_32 : CS_MODE_64,&handle) ||
        cs_option(handle,CS_OPT_SYNTAX,CS_OPT_SYNTAX_ATT) ||
        cs_option(handle,CS_OPT_DETAIL,detail ? CS_OPT_ON : CS_OPT_OFF))
        return 3;
    auto *record=cs_malloc(handle);
    if (!record) return 3;
    auto loop=[&](unsigned repeat) {
        Counts total;
        for (unsigned n=0;n<repeat;++n)
            for (auto span:spans) {
                const uint8_t *code=bytes.data()+span.offset;
                size_t left=span.length;
                uint64_t pc=span.address;
                while (left) {
                    if (cs_disasm_iter(handle,&code,&left,&pc,record)) {
                        ++total.valid;
                        total.hash+=record->id+record->size+uint8_t(record->mnemonic[0])+
                                    uint8_t(record->op_str[0]);
                        if (detail) total.hash+=record->detail->x86.op_count;
                    } else {
                        ++total.rejected;
                        ++code;
                        --left;
                        ++pc;
                    }
                }
            }
        return total;
    };
    const auto first=loop(1);
    const auto start=std::chrono::steady_clock::now();
    const auto cpu0=std::clock();
    const auto content=loop(reps);
    const auto cpu1=std::clock();
    const auto elapsed=std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now()-start).count();
    if (content.valid!=first.valid*reps || content.rejected!=first.rejected*reps ||
        content.hash!=first.hash*reps)
        return 4;
    std::cout << (uint64_t(cpu1-cpu0)*1000000000/CLOCKS_PER_SEC) << ' ' << elapsed << ' '
              << first.valid << ' ' << first.rejected << ' ' << first.hash << '\n';
    cs_free(record,1);
    return cs_close(&handle);
}
