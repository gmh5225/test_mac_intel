// A feature can describe zero, one or multiple operations.
#include <string_view>
using std::string_view;
constexpr string_view list(string_view text) { return text; }
#ifdef BEFORE
#define ROW(label, ...) constexpr auto label = list(#__VA_ARGS__);
#else
#define ROW(label, ...) constexpr auto label = list("" #__VA_ARGS__);
#endif
ROW(mode)
ROW(solo, alpha)
ROW(many, alpha, beta, gamma)
static_assert(mode.empty());
static_assert(solo == "alpha");
static_assert(many == "alpha, beta, gamma");
int main() { return 0; }
