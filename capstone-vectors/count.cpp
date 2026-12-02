#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

struct CountState {
    std::vector<std::vector<std::string>> stack;
    std::map<std::string, unsigned long long> paths;
    ~CountState() {
        if (!stack.empty()) std::abort();
        for (const auto &[path, count] : paths)
            std::fprintf(stderr, "GUARDS\t%llu\t%s\n", count, path.c_str());
    }
};
static CountState &state() { static CountState value; return value; }
extern "C" void guard_begin() { state().stack.emplace_back(); }
extern "C" bool guard_visit(const char *fn, unsigned line, bool rejected)
{
    std::string point(fn);point+='@';point+=std::to_string(line);point+=rejected?'!':'+';
    auto &s=state();
    if (s.stack.empty()) ++s.paths["unscoped/"+point];
    else s.stack.back().push_back(point);
    return rejected;
}
extern "C" void guard_end(bool ok)
{
    auto &s=state();if (s.stack.empty()) std::abort();
    std::string key=ok?"ok":"invalid";
    for (const auto &name:s.stack.back()) {key+='/';key+=name;}
    ++s.paths[key];s.stack.pop_back();
}

