#include <stdint.h>
#include <stdlib.h>

extern int64_t __security_check_cookie(int64_t);

/* neverd.entry: 0x140001000 */
int64_t checked_caller(void) {
    rand();
    __security_check_cookie((uint64_t)0x2F);
    return 0x13;
}

static unsigned cookie_calls;
int64_t __security_check_cookie(int64_t cookie) {
  cookie_calls += cookie == 47;
  return 0;
}
int main(void) { return checked_caller() != 19 || cookie_calls != 1; }
