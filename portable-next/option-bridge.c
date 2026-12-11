#include <capstone/capstone.h>
CAPSTONE_EXPORT cs_err probe_option(csh handle, cs_opt_type type, size_t value)
{
    return cs_option(handle,type,value);
}
