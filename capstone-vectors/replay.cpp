#include "trace.h"
#include "arch/X86/X86GenSimpleOutput.inc"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <map>
#include <random>
#include <vector>

static void require(bool pass) { if (!pass) std::abort(); }
constexpr size_t HeaderSize=offsetof(cs_detail,x86);
constexpr size_t StateSize=offsetof(cs_x86,operands);
constexpr size_t PairSize=sizeof(cs_x86_op)*2;
constexpr size_t FrontSize=HeaderSize+StateSize+PairSize;
constexpr size_t OwnedSize=HeaderSize+sizeof(cs_x86);
using Header=std::array<unsigned char,HeaderSize>;
using State=std::array<unsigned char,StateSize>;
using Pair=std::array<unsigned char,PairSize>;
using Front=std::array<unsigned char,FrontSize>;
struct Parts { unsigned header,state,pair; };
struct Row { X86SimpleOutput output; unsigned shape; };
struct Event { unsigned row; uint16_t first,second; uint8_t opcode,rex,modrm; };
static std::vector<Header> headers;
static std::vector<State> states;
static std::vector<Pair> pairs;
static std::vector<Front> fronts;
static std::vector<Parts> parts;
static std::vector<Row> rows;
using RowKey=std::array<unsigned char,sizeof(X86SimpleOutput)>;
static std::map<RowKey,unsigned> ids;

template<class T> static unsigned intern(std::vector<T> &table, const unsigned char *bytes)
{
    T value;
    std::memcpy(value.data(),bytes,value.size());
    auto found=std::find(table.begin(),table.end(),value);
    if (found!=table.end()) return static_cast<unsigned>(found-table.begin());
    table.push_back(value);
    return static_cast<unsigned>(table.size()-1);
}
static unsigned add_row(const X86SimpleOutput &row)
{
    require(row.operand_count<=2);
    RowKey bytes;
    std::memcpy(bytes.data(),&row,sizeof row);
    const unsigned next=static_cast<unsigned>(rows.size());
    auto result=ids.emplace(bytes,next);
    if (!result.second) return result.first->second;
    cs_detail d;
    std::memset(&d,0xa5,sizeof d);
    X86_writeSimpleDetail(&d,&row,0,0,0,0,0);
    const auto *raw=reinterpret_cast<const unsigned char *>(&d);
    const unsigned shape=intern(fronts,raw);
    if (shape==parts.size())
        parts.push_back({intern(headers,raw),intern(states,raw+HeaderSize),intern(pairs,raw+HeaderSize+StateSize)});
    rows.push_back({row,shape});
    return next;
}
using Writer=void(cs_detail &, const Row &, const Event &);
__attribute__((noinline)) static void original(cs_detail &d,const Row &r,const Event &e)
{
    X86_writeSimpleDetail(&d,&r.output,e.opcode,e.rex,e.modrm,e.first,e.second);
}
static inline void complete(cs_detail &d,const Row &r,const Event &e)
{
    auto *out=reinterpret_cast<unsigned char *>(&d);
    std::memset(out+FrontSize,0,OwnedSize-FrontSize);
    auto &x=d.x86;
    x.opcode[0]=e.opcode; x.rex=e.rex; x.modrm=e.modrm;
    if (r.output.operand_count) x.operands[0].reg=static_cast<x86_reg>(e.first);
    if (r.output.operand_count>1) x.operands[1].reg=static_cast<x86_reg>(e.second);
    x.encoding.modrm_offset=r.output.modrm_offset;
    x.encoding.imm_offset=r.output.imm_offset;
    x.encoding.imm_size=r.output.imm_size;
}
__attribute__((noinline)) static void front(cs_detail &d,const Row &r,const Event &e)
{
    std::memcpy(&d,fronts[r.shape].data(),FrontSize);
    complete(d,r,e);
}
__attribute__((noinline)) static void pieces(cs_detail &d,const Row &r,const Event &e)
{
    auto *out=reinterpret_cast<unsigned char *>(&d);
    const Parts &s=parts[r.shape];
    std::memcpy(out,headers[s.header].data(),HeaderSize);
    std::memcpy(out+HeaderSize,states[s.state].data(),StateSize);
    std::memcpy(out+HeaderSize+StateSize,pairs[s.pair].data(),PairSize);
    complete(d,r,e);
}
static Writer *writers[]={original,front,pieces};
int main(int argc,char **argv)
{
    require(argc==3 && FrontSize<OwnedSize);
    for (const auto &r:x86_simple_outputs) add_row(r);
    std::vector<Event> events;
    if (!std::strcmp(argv[1],"--self")) {
        for (unsigned i=0;i<rows.size();++i)
            for (unsigned j=0;j<8;++j)
                events.push_back({i,static_cast<uint16_t>(33*i+j),static_cast<uint16_t>(127*j),static_cast<uint8_t>(i),static_cast<uint8_t>(3*j),static_cast<uint8_t>(i*j)});
    } else {
        FILE *f=std::fopen(argv[1],"rb");require(f);
        ScalarDetailInput input;
        size_t size;
        while ((size=std::fread(&input,1,sizeof input,f))==sizeof input) {
            events.push_back({add_row(input.row),input.first,input.second,input.opcode,input.rex,input.modrm});
        }
        require(!size && !std::ferror(f) && std::feof(f));
        require(!std::fclose(f));
    }
    require(!events.empty());
    for (size_t i=0;i<events.size();++i) {
        const Event &e=events[i];const Row &r=rows[e.row];
        cs_detail expected,actual;
        unsigned char fill=static_cast<unsigned char>(0xa5+i);
        std::memset(&expected,fill,sizeof expected);
        original(expected,r,e);
        for (Writer *write:{front,pieces}) {
            std::memset(&actual,fill,sizeof actual);
            write(actual,r,e);
            if (std::memcmp(&actual,&expected,sizeof actual)) {
                std::fprintf(stderr,"detail differs at input %zu shape %u\n",i,r.shape);
                return 2;
            }
        }
    }
    std::printf("shapes %zu %zu %zu %zu %zu %zu %zu %zu %zu\n",events.size(),rows.size(),fronts.size(),headers.size(),states.size(),pairs.size(),FrontSize,OwnedSize,sizeof(ScalarDetailInput));
    if (!std::strcmp(argv[1],"--self"))return 0;
    std::mt19937 rng(static_cast<unsigned>(std::strtoul(argv[2],nullptr,10)));
    std::vector<cs_detail> records(32);
    for (unsigned mask:{0U,31U}) {
        uint64_t truth=0;
        const size_t repeats=std::max<size_t>(1,(400000+events.size()-1)/events.size());
        for (unsigned b=0;b<19;++b) {
            std::array<unsigned,3> sequence{0,1,2};
            std::shuffle(sequence.begin(),sequence.end(),rng);
            auto run=[&](unsigned which) {
                uint64_t checksum=0;
                Writer *write=writers[which];
                const auto start=std::chrono::steady_clock::now();
                const auto clock=std::clock();
                for (size_t rep=0;rep<repeats;++rep)
                    for (size_t i=0;i<events.size();++i) {
                        const auto &e=events[i];auto &d=records[i&mask];
                        write(d,rows[e.row],e);
                        checksum+=d.x86.eflags+d.x86.op_count+d.x86.operands[0].reg+d.x86.opcode[0];
                    }
                const auto cpu=static_cast<int64_t>(std::clock()-clock)*1000000000/CLOCKS_PER_SEC;
                const auto wall=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
                if (!truth)truth=checksum;
                require(checksum==truth && cpu>0 && wall>0);
                std::printf("%u %u %u %lld %lld %llu\n",mask,b,which,(long long)cpu,(long long)wall,(unsigned long long)checksum);
            };
            for (auto who:sequence)run(who);
            for (auto i=sequence.rbegin();i!=sequence.rend();++i)run(*i);
        }
    }
}
