
#include <capstone/capstone.h>
CAPSTONE_EXPORT cs_err nd_probe_option(csh h, cs_opt_type t, size_t v)
{
    return cs_option(h,t,v);
}
