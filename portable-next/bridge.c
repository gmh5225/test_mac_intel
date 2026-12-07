#include <capstone/capstone.h>
CAPSTONE_EXPORT cs_err nd_probe_option(csh handle, cs_opt_type option, size_t value)
{
    return cs_option(handle,option,value);
}
