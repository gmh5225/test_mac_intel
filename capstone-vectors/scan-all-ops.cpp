#define main run_existing_guarded_domain
#include "public-verify.cpp"
#undef main
#include <array>

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    API before(argv[1]), candidate(argv[2]);
    if (before.iter == candidate.iter) return 3;
    const size_t page = static_cast<size_t>(sysconf(_SC_PAGESIZE));
    auto *area = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0));
    if (area == MAP_FAILED || mprotect(area + page, page, PROT_NONE)) return 4;
    const std::array<uint8_t, 4> prefixes[] = {{0}, {1,0x66}, {1,0x67}, {1,0xf2}, {1,0xf3},
        {1,0x48}, {1,0x0f}, {2,0x66,0x0f}, {2,0x48,0x0f}, {2,0xf3,0x0f}, {2,0xf2,0x0f},
        {3,0x66,0x48,0x0f}, {3,0xf2,0x49,0x0f}, {3,0xf3,0x41,0x0f}};
    for (cs_mode mode : {CS_MODE_16, CS_MODE_32, CS_MODE_64}) {
        for (bool skip : {false, true}) {
            Machine left(before,mode,false,false,skip), right(candidate,mode,false,false,skip);
            for (const auto &prefix : prefixes) {
                unsigned offset=prefix[0];uint8_t bytes[15]{};
                std::memcpy(bytes,prefix.data()+1,offset);
                for (unsigned op=0; op<256; ++op) for (unsigned mr=0; mr<256; ++mr) {
                    bytes[offset]=uint8_t(op);bytes[offset+1]=uint8_t(mr);
                    for(unsigned i=offset+2; i<sizeof(bytes); ++i) bytes[i]=uint8_t(random_word());
                    for(unsigned length : {offset,offset+1,offset+2,offset+3,offset+6,15u}) {
                        uint8_t *input=area+page-length;std::memcpy(input,bytes,length);
                        compare(left,right,input,length,false);
                    }
                }
            }
        }
    }
    std::printf("%llu\n",(unsigned long long)verified);
    return munmap(area,2*page)!=0;
}
