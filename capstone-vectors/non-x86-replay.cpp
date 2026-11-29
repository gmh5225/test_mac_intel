#include "bulk_shared.h"

extern "C" size_t cs_disasm_default(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn**);
extern "C" size_t full_foreign_array(csh,const uint8_t*,size_t,uint64_t,size_t,cs_insn**);

struct Counts {
    uint64_t accepted = 0;
    uint64_t rejected = 0;
    uint64_t decoded_bytes = 0;
    uint64_t skipped_bytes = 0;
    uint64_t boundaries = 14695981039346656037ull;
    uint64_t fields = 14695981039346656037ull;
    uint64_t values = 0;
};

static void boundary(Counts& c, uint64_t ip, size_t n, bool valid) {
    c.boundaries = (c.boundaries ^ ip) * 1099511628211ull;
    c.boundaries = (c.boundaries ^ ((n << 1) | valid)) * 1099511628211ull;
    if (valid) { ++c.accepted; c.decoded_bytes += n; }
    else { ++c.rejected; c.skipped_bytes += n; }
}
static void bytes_hash(uint64_t& h, const void* data, size_t n) {
    const auto* p = static_cast<const uint8_t*>(data);
    for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 1099511628211ull;
}
static void value(Counts& c, const cs_insn& x, bool detail) {
    c.values += x.id + std::strlen(x.mnemonic) + std::strlen(x.op_str);
    if (detail) c.values += x.detail->groups_count + x.detail->regs_read_count + x.detail->regs_write_count;
}

int main(int argc, char** argv) {
    require(argc == 8);
    const std::string variant=argv[7];
    decltype(&cs_disasm) read = variant=="public" ? cs_disasm :
        variant=="generic" ? cs_disasm_default : full_foreign_array;
    require(variant=="public" || variant=="generic" || variant=="foreign");
    size_t groups[6]={}, maximum=0;
    const std::string action = argv[1], guest = argv[2];
    const bool oracle = action == "oracle", audit = action == "audit";
    require(oracle || audit || action == "time");
    bool detail = std::stoi(argv[5]) != 0;
    unsigned reps = static_cast<unsigned>(std::stoul(argv[6]));
    require(reps > 0);
    std::ifstream file(argv[3],std::ios::binary), ranges(argv[4]);
    require(file.good() && ranges.good());
    std::vector<uint8_t> blob(std::istreambuf_iterator<char>(file), {});
    std::vector<Span> spans;
    Span s{};
    while (ranges >> s.offset >> s.length >> s.address) {
        require(s.length && s.offset <= blob.size() && s.length <= blob.size()-s.offset);
        spans.push_back(s);
    }
    require(!spans.empty() && ranges.eof());
    csh h = open_handle(guest,detail);
    cs_insn* one = oracle ? cs_malloc(h) : nullptr;
    require(!oracle || one);
    const size_t step = guest == "32" || guest == "64" ? 1 : guest == "riscv64" ? 2 : 4;
    Counts c;
    const auto wall = std::chrono::steady_clock::now();
    const auto cpu = std::clock();
    for (unsigned repeat = 0; repeat < reps; ++repeat) for (const Span& span : spans) {
        size_t left = span.length;
        auto p = blob.data() + span.offset;
        uint64_t ip = span.address;
        while (left) {
            if (oracle) {
                const uint8_t* q = p; size_t size = left; uint64_t pc = ip;
                if (cs_disasm_iter(h,&q,&size,&pc,one)) {
                    require(one->size && one->size <= left && q == p+one->size && size == left-one->size && pc == ip+one->size);
                    boundary(c,ip,one->size,true);
                    p += one->size; left = size; ip = pc;
                    continue;
                }
                require(q == p && size == left && pc == ip && cs_errno(h)==CS_ERR_OK);
            } else {
                cs_insn* out = nullptr;
                size_t n = read(h,p,left,ip,0,&out);
                if (audit) {
                    const unsigned bucket=n==0 ? 0 : n==1 ? 1 : n<8 ? 2 : n<32 ? 3 : n<83 ? 4 : 5;
                    ++groups[bucket];
                    maximum=std::max(maximum,n);
                }
                require(cs_errno(h) == CS_ERR_OK && ((n != 0) == (out != nullptr)));
                for (size_t i=0; i<n; ++i) {
                    const auto& x = out[i];
                    require(x.size && x.size <= left && x.address == ip);
                    if (audit) {
                        require(x.size<=sizeof(x.bytes) && !std::memcmp(p,x.bytes,x.size) && (x.detail!=nullptr)==detail);
                        bytes_hash(c.fields,&x,offsetof(cs_insn,detail));
                        if (detail) bytes_hash(c.fields,x.detail,sizeof(*x.detail));
                    }
                    value(c,x,detail);
                    boundary(c,ip,x.size,true);
                    p += x.size; left -= x.size; ip += x.size;
                }
                if (out) cs_free(out,n);
                if (!left) break;
            }
            const auto skip = std::min(step,left);
            boundary(c,ip,skip,false);
            p += skip; left -= skip; ip += skip;
        }
    }
    const auto cpu_ns = (std::clock()-cpu)*1000000000ull/CLOCKS_PER_SEC;
    const auto wall_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-wall).count();
    if (one) cs_free(one,1);
    require(cs_close(&h) == CS_ERR_OK);
    std::cout << cpu_ns << ' ' << wall_ns << ' ' << c.accepted << ' ' << c.rejected << ' ' << c.decoded_bytes << ' ' << c.skipped_bytes << ' ' << c.boundaries << ' ' << c.fields << ' ' << c.values;
    for (auto v:groups) std::cout << ' ' << v;
    std::cout << ' ' << maximum << '\n';
}

