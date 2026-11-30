typedef struct walker walker;

#define _GNU_SOURCE 1
#include <stdint.h>

#include <search.h>
enum order { first, last };
struct walker { VISIT visit; enum order order; };

typedef enum order order;

/* neverd.entry: 0x140001000 */
int32_t probe_walk(walker* walk) {
    return 0;
}
