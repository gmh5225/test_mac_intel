#include <array>
#include <cstdint>
#include <cstdio>
#include <dlfcn.h>
using Fn = void (*)(unsigned, unsigned, unsigned *);
int main(int argc, char **argv) {
    if (argc != 3) return 1;
    void *old = dlopen(argv[1], RTLD_LOCAL | RTLD_NOW);
    void *newer = dlopen(argv[2], RTLD_LOCAL | RTLD_NOW);
    if (!old || !newer) return 2;
    auto a = reinterpret_cast<Fn>(dlsym(old, "inspect_pair"));
    auto b = reinterpret_cast<Fn>(dlsym(newer, "inspect_pair"));
    if (!a || !b || a == b) return 3;
    unsigned states = 0, matched = 0;
    for (unsigned index = 0; index < 65540; ++index) {
        constexpr unsigned wide[] = { 0x10000u, 0x7fffffffu, 0x80000000u, UINT32_MAX };
        unsigned id = index < 65536 ? index : wide[index-65536];
        for (unsigned mode = 0; mode != 32; ++mode) {
            std::array<unsigned,5> x{}, y{};
            a(id,mode,x.data());
            b(id,mode,y.data());
            if (x != y) { std::fprintf(stderr,"id %u option %u\n",id,mode); return 4; }
            ++states;
            matched += x[0];
        }
    }
    std::printf("%u %u\n",states,matched);
    return matched == 8*32 ? 0 : 5;
}
