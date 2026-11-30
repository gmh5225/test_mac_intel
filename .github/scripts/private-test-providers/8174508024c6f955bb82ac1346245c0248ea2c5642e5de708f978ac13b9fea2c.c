#include <stdint.h>
#include <stddef.h>
static unsigned calls;
static int puts(const char *s) {
  ++calls;
  return s[0] == 0x25 && s[1] == 0 ? 1 : -1;
}
static size_t wcslen(const wchar_t *s) {
  ++calls;
  return sizeof(wchar_t) == 2 && s[0] == 0x25 && s[1] == 0x73 && s[2] == 0
             ? 2 : 0;
}

uint32_t read_string() {
    return puts("%");
}


int main(void) { return read_string() != 1 || calls != 1; }
