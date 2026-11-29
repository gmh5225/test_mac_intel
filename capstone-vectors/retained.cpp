#include "bulk_shared.h"
#include <sys/resource.h>
#include <malloc.h>
#include <climits>

struct Counts {
    uint64_t accepted = 0;
    uint64_t rejected = 0;
    uint64_t decoded_bytes = 0;
    uint64_t skipped_bytes = 0;
    uint64_t boundaries = 14695981039346656037ull;
    uint64_t fields = 14695981039346656037ull;
    uint64_t values = 0;
    uint64_t batches = 0, max_records = 0, live_output_bytes = 0;
};

extern "C" {
void* retain_new(uint32_t bits, bool detail, bool fast, size_t limit, bool drop);
void retain_delete(void*);
void retain_span(void*, const uint8_t*, size_t, uint64_t, Counts*);
}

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
static void value(Counts& c, const cs_insn& x, csh handle, bool detail) {
    uint64_t v=x.id;
    for (const char* text : {x.mnemonic,x.op_str}) {
        const size_t length=std::strlen(text);
        v+=length+(length?static_cast<unsigned char>(text[length-1]):0);
    }
    if (detail) {
        cs_regs reads,writes;
        uint8_t nr=0,nw=0;
        require(x.detail && cs_regs_access(handle,&x,reads,&nr,writes,&nw)==CS_ERR_OK);
        for (unsigned i=0;i<nr;++i) v+=reads[i];
        for (unsigned i=0;i<nw;++i) v+=writes[i];
        const cs_x86& fields=x.detail->x86;
        v+=fields.eflags+x.detail->groups_count;
        for (unsigned i=0;i<fields.op_count;++i) {
            const auto& op=fields.operands[i]; v+=op.type+op.access+op.size;
            if (op.type==X86_OP_REG) v+=op.reg;
            else if (op.type==X86_OP_IMM) v+=op.imm;
            else if (op.type==X86_OP_MEM)
                v+=uint64_t(op.mem.segment)+op.mem.base+op.mem.index+op.mem.scale+op.mem.disp;
        }
    }
    c.values+=v;
}

int main(int argc, char** argv) {
    require(argc == 9);
    const std::string allocator=argv[8];
    if (allocator!="default") {
        // Match the mmap threshold in both halves of the trim comparison.
        require(mallopt(M_MMAP_THRESHOLD,128 * 1024));
        require(mallopt(M_TRIM_THRESHOLD,allocator.find("keep")==0 ? INT_MAX : 128 * 1024));
        if (allocator.find("brk")!=std::string::npos) require(mallopt(M_MMAP_MAX,0));
    }
    const size_t limit = std::stoull(argv[7]);
    const std::string action = argv[1], guest = argv[2];
    const bool oracle = action == "oracle", audit = action == "audit";
    const bool iced = action=="intel" || action=="fast" || action=="fast-fresh";
    require((guest=="32" || guest=="64") && (iced || oracle || audit || action=="time"));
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
    csh h = iced ? 0 : open_handle(guest,detail);
    void* state=iced ? retain_new(unsigned(std::stoul(guest)),detail,action!="intel",limit,action=="fast-fresh") : nullptr;
    cs_insn* one = oracle ? cs_malloc(h) : nullptr;
    require(!oracle || one);
    const size_t step = guest == "32" || guest == "64" ? 1 : guest == "riscv64" ? 2 : 4;
    Counts c;
    struct rusage at_start{}; require(getrusage(RUSAGE_SELF,&at_start)==0);
    const auto wall = std::chrono::steady_clock::now();
    const auto cpu = std::clock();
    for (unsigned repeat = 0; repeat < reps; ++repeat) for (const Span& span : spans) {
        if (iced) {
            retain_span(state,blob.data()+span.offset,span.length,span.address,&c);
            continue;
        }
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
                size_t n = cs_disasm(h,p,left,ip,limit,&out);
                if (n) {
                    ++c.batches;
                    c.max_records=std::max(c.max_records,static_cast<uint64_t>(n));
                    c.live_output_bytes=std::max(c.live_output_bytes,n*static_cast<uint64_t>(sizeof(cs_insn)+(detail?sizeof(cs_detail):0)));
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
                    value(c,x,h,detail);
                    boundary(c,ip,x.size,true);
                    p += x.size; left -= x.size; ip += x.size;
                }
                if (out) cs_free(out,n);
                if (!left) break;
                if (limit && n==limit) continue;
            }
            const auto skip = std::min(step,left);
            boundary(c,ip,skip,false);
            p += skip; left -= skip; ip += skip;
        }
    }
    const auto cpu_ns = (std::clock()-cpu)*1000000000ull/CLOCKS_PER_SEC;
    const auto wall_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-wall).count();
    struct rusage at_end{}; require(getrusage(RUSAGE_SELF,&at_end)==0);
    if (one) cs_free(one,1);
    if (state) retain_delete(state);
    if (h) require(cs_close(&h) == CS_ERR_OK);
    struct rusage usage{};
    require(getrusage(RUSAGE_SELF,&usage)==0);
    std::cout << cpu_ns << ' ' << wall_ns << ' ' << c.accepted << ' ' << c.rejected << ' ' << c.decoded_bytes << ' ' << c.skipped_bytes << ' ' << c.boundaries << ' ' << c.fields << ' ' << c.values << ' ' << c.batches << ' ' << c.max_records << ' ' << c.live_output_bytes << ' ' << usage.ru_maxrss << ' ' << (at_end.ru_minflt-at_start.ru_minflt) << ' ' << (at_end.ru_majflt-at_start.ru_majflt) << ' ' << (at_end.ru_nvcsw-at_start.ru_nvcsw) << ' ' << (at_end.ru_nivcsw-at_start.ru_nivcsw) << '\n';
}

