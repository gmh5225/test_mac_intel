// Extracted from the public MIT-licensed NeverSight/testbins C++ EH probes.
#include <stdint.h>
extern "C" int puts(const char*);
namespace sample_75 {
alignas(16) static struct {uint8_t b[65536];} g_404000_bytes;
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_404000_bytes.b[312]);
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_404000_bytes.b[312]);
int32_t sub_401080(void) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[312]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404000 { uint32_t value; };
    struct eh_type_404030 { uint32_t value; };
    struct eh_type_404060 : eh_type_404030 {};
    *eh_word = 0u;
    try {
        try {
            eh_cleanup eh_local_3{eh_word, 10u};
            throw eh_type_404000{31u};
        } catch (const eh_type_404000 &caught_2) {
            if (caught_2.value == 31u) {
                try {
                    throw eh_type_404060{eh_type_404030{11u}};
                } catch (const eh_type_404030 &caught_5) {
                    *eh_word = *eh_word + 1u;
                    return (caught_2.value + caught_5.value);
                }
            } else {
                *eh_word = *eh_word + 1u;
                return 4294967096u;
            }
        }
    } catch (...) {
        *eh_word = *eh_word + 1u;
        return 4294966996u;
    }
}
int32_t sub_401210(void) {
    struct eh_type_404000 { uint32_t value; };
    try {
        try {
            throw eh_type_404000{42u};
        } catch (const eh_type_404000 &) {
            throw;
        }
    } catch (const eh_type_404000 &caught_0) {
        return caught_0.value;
    }
}
int32_t sub_4012C0(void) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[312]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404000 { uint32_t value; };
    volatile uint8_t eh_byte_56 = 0;
    volatile uint8_t eh_byte_29 = 0;
    eh_byte_29 = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_404000{37u};
    } catch (const eh_type_404000 &caught_0) {
        const uint8_t eh_read_26 = eh_byte_29;
        return (caught_0.value + eh_read_26);
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
*nested_word=0x12345678u;
if ((uint32_t)sub_401080()!=42u || *nested_word!=11u) return 1;
if ((uint32_t)sub_401210()!=42u) return 4;
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4012C0()!=42u || *buffer_word!=index+100u) return 3;
}
return 0;
}
}
namespace sample_81 {
alignas(16) static struct {uint8_t b[65536];} g_404000_bytes;
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_404000_bytes.b[304]);
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_404000_bytes.b[304]);
int32_t sub_401080(void) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[304]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404000 { uint32_t value; };
    struct eh_type_404030 { uint32_t value; };
    struct eh_type_404060 : eh_type_404030 {};
    *eh_word = 0u;
    try {
        try {
            eh_cleanup eh_local_3{eh_word, 10u};
            throw eh_type_404000{31u};
        } catch (const eh_type_404000 &caught_2) {
            if (caught_2.value == 31u) {
                try {
                    throw eh_type_404060{eh_type_404030{11u}};
                } catch (const eh_type_404030 &caught_5) {
                    *eh_word = *eh_word + 1u;
                    return (caught_2.value + caught_5.value);
                }
            } else {
                *eh_word = *eh_word + 1u;
                return 4294967096u;
            }
        }
    } catch (...) {
        *eh_word = *eh_word + 1u;
        return 4294966996u;
    }
}
int32_t sub_401210(void) {
    struct eh_type_404000 { uint32_t value; };
    try {
        try {
            throw eh_type_404000{42u};
        } catch (const eh_type_404000 &) {
            throw;
        }
    } catch (const eh_type_404000 &caught_0) {
        return caught_0.value;
    }
}
int32_t sub_4012C0(void) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[304]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404000 { uint32_t value; };
    volatile uint8_t eh_byte_56 = 0;
    volatile uint8_t eh_byte_29 = 0;
    eh_byte_29 = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_404000{37u};
    } catch (const eh_type_404000 &caught_0) {
        const uint8_t eh_read_26 = eh_byte_29;
        return (caught_0.value + eh_read_26);
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
*nested_word=0x12345678u;
if ((uint32_t)sub_401080()!=42u || *nested_word!=11u) return 1;
if ((uint32_t)sub_401210()!=42u) return 4;
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4012C0()!=42u || *buffer_word!=index+100u) return 3;
}
return 0;
}
}
namespace sample_144 {
alignas(16) static struct {uint8_t b[65536];} g_405000_bytes;
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_405000_bytes.b[176]);
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_405000_bytes.b[176]);
int32_t sub_4011B0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[176]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405018 { uint32_t value; };
    struct eh_type_405068 { uint32_t value; };
    struct eh_type_405040 : eh_type_405068 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_405018{31u};
            } catch (const eh_type_405018 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_405040{eh_type_405068{11u}};
                    } catch (const eh_type_405068 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_401340(void) {
    struct eh_type_405018 { uint32_t value; };
    try {
        try {
            throw eh_type_405018{42u};
        } catch (const eh_type_405018 &) {
            throw;
        }
    } catch (const eh_type_405018 &caught_0) {
        return caught_0.value;
    }
}
int32_t sub_4013F0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[176]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405018 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_405018{37u};
    } catch (const eh_type_405018 &caught_0) {
        const uint8_t eh_read_25 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (eh_read_25 + caught_0.value);
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
*nested_word=0x12345678u;
if ((uint32_t)sub_4011B0(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_4011B0(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_401340()!=42u) return 4;
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4013F0(index)!=42u || *buffer_word!=index+100u) return 3;
}
return 0;
}
}
namespace sample_150 {
alignas(16) static struct {uint8_t b[65536];} g_404000_bytes;
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_404000_bytes.b[176]);
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_404000_bytes.b[176]);
int32_t sub_4010D0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[176]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404018 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_404018{37u};
    } catch (const eh_type_404018 &caught_0) {
        const uint8_t eh_read_24 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (caught_0.value + eh_read_24);
    }
}
int32_t sub_401190(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[176]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404018 { uint32_t value; };
    struct eh_type_404068 { uint32_t value; };
    struct eh_type_404040 : eh_type_404068 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_404018{31u};
            } catch (const eh_type_404018 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_404040{eh_type_404068{11u}};
                    } catch (const eh_type_404068 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_4012E0(void) {
    struct eh_type_404018 { uint32_t value; };
    try {
        try {
            throw eh_type_404018{42u};
        } catch (const eh_type_404018 &) {
            throw;
        }
    } catch (const eh_type_404018 &caught_0) {
        return caught_0.value;
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4010D0(index)!=42u || *buffer_word!=index+100u) return 3;
}
*nested_word=0x12345678u;
if ((uint32_t)sub_401190(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_401190(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_4012E0()!=42u) return 4;
return 0;
}
}
namespace sample_156 {
alignas(16) static struct {uint8_t b[65536];} g_405000_bytes;
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_405000_bytes.b[184]);
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_405000_bytes.b[184]);
int32_t sub_4011B0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[184]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405020 { uint32_t value; };
    struct eh_type_405070 { uint32_t value; };
    struct eh_type_405048 : eh_type_405070 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_405020{31u};
            } catch (const eh_type_405020 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_405048{eh_type_405070{11u}};
                    } catch (const eh_type_405070 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_401330(void) {
    struct eh_type_405020 { uint32_t value; };
    try {
        try {
            throw eh_type_405020{42u};
        } catch (const eh_type_405020 &) {
            throw;
        }
    } catch (const eh_type_405020 &caught_0) {
        return caught_0.value;
    }
}
int32_t sub_4013E0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[184]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405020 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_405020{37u};
    } catch (const eh_type_405020 &caught_0) {
        const uint8_t eh_read_25 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (eh_read_25 + caught_0.value);
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
*nested_word=0x12345678u;
if ((uint32_t)sub_4011B0(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_4011B0(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_401330()!=42u) return 4;
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4013E0(index)!=42u || *buffer_word!=index+100u) return 3;
}
return 0;
}
}
namespace sample_162 {
alignas(16) static struct {uint8_t b[65536];} g_404000_bytes;
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_404000_bytes.b[184]);
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_404000_bytes.b[184]);
int32_t sub_4010D0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[184]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404020 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_404020{37u};
    } catch (const eh_type_404020 &caught_0) {
        const uint8_t eh_read_24 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (caught_0.value + eh_read_24);
    }
}
int32_t sub_401170(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[184]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404020 { uint32_t value; };
    struct eh_type_404070 { uint32_t value; };
    struct eh_type_404048 : eh_type_404070 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_404020{31u};
            } catch (const eh_type_404020 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_404048{eh_type_404070{11u}};
                    } catch (const eh_type_404070 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_4012B0(void) {
    struct eh_type_404020 { uint32_t value; };
    try {
        try {
            throw eh_type_404020{42u};
        } catch (const eh_type_404020 &) {
            throw;
        }
    } catch (const eh_type_404020 &caught_0) {
        return caught_0.value;
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4010D0(index)!=42u || *buffer_word!=index+100u) return 3;
}
*nested_word=0x12345678u;
if ((uint32_t)sub_401170(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_401170(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_4012B0()!=42u) return 4;
return 0;
}
}
namespace sample_240 {
alignas(16) static struct {uint8_t b[65536];} g_405000_bytes;
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_405000_bytes.b[256]);
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_405000_bytes.b[256]);
int32_t sub_4011B0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[256]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405064 { uint32_t value; };
    struct eh_type_4050B4 { uint32_t value; };
    struct eh_type_40508C : eh_type_4050B4 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_405064{31u};
            } catch (const eh_type_405064 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_40508C{eh_type_4050B4{11u}};
                    } catch (const eh_type_4050B4 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_401340(void) {
    struct eh_type_405064 { uint32_t value; };
    try {
        try {
            throw eh_type_405064{42u};
        } catch (const eh_type_405064 &) {
            throw;
        }
    } catch (const eh_type_405064 &caught_0) {
        return caught_0.value;
    }
}
int32_t sub_4013F0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[256]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405064 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_405064{37u};
    } catch (const eh_type_405064 &caught_0) {
        const uint8_t eh_read_25 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (eh_read_25 + caught_0.value);
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
*nested_word=0x12345678u;
if ((uint32_t)sub_4011B0(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_4011B0(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_401340()!=42u) return 4;
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4013F0(index)!=42u || *buffer_word!=index+100u) return 3;
}
return 0;
}
}
namespace sample_246 {
alignas(16) static struct {uint8_t b[65536];} g_404000_bytes;
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_404000_bytes.b[256]);
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_404000_bytes.b[256]);
int32_t sub_4010E0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[256]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404064 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_404064{37u};
    } catch (const eh_type_404064 &caught_0) {
        const uint8_t eh_read_24 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (caught_0.value + eh_read_24);
    }
}
int32_t sub_401190(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[256]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404064 { uint32_t value; };
    struct eh_type_4040B4 { uint32_t value; };
    struct eh_type_40408C : eh_type_4040B4 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_404064{31u};
            } catch (const eh_type_404064 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_40408C{eh_type_4040B4{11u}};
                    } catch (const eh_type_4040B4 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_4012E0(void) {
    struct eh_type_404064 { uint32_t value; };
    try {
        try {
            throw eh_type_404064{42u};
        } catch (const eh_type_404064 &) {
            throw;
        }
    } catch (const eh_type_404064 &caught_0) {
        return caught_0.value;
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4010E0(index)!=42u || *buffer_word!=index+100u) return 3;
}
*nested_word=0x12345678u;
if ((uint32_t)sub_401190(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_401190(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_4012E0()!=42u) return 4;
return 0;
}
}
namespace sample_252 {
alignas(16) static struct {uint8_t b[65536];} g_405000_bytes;
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_405000_bytes.b[312]);
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_405000_bytes.b[312]);
int32_t sub_4011B0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[312]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_40509C { uint32_t value; };
    struct eh_type_4050EC { uint32_t value; };
    struct eh_type_4050C4 : eh_type_4050EC {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_40509C{31u};
            } catch (const eh_type_40509C &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_4050C4{eh_type_4050EC{11u}};
                    } catch (const eh_type_4050EC &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_401330(void) {
    struct eh_type_40509C { uint32_t value; };
    try {
        try {
            throw eh_type_40509C{42u};
        } catch (const eh_type_40509C &) {
            throw;
        }
    } catch (const eh_type_40509C &caught_0) {
        return caught_0.value;
    }
}
int32_t sub_4013E0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[312]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_40509C { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_40509C{37u};
    } catch (const eh_type_40509C &caught_0) {
        const uint8_t eh_read_25 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (eh_read_25 + caught_0.value);
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
*nested_word=0x12345678u;
if ((uint32_t)sub_4011B0(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_4011B0(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_401330()!=42u) return 4;
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4013E0(index)!=42u || *buffer_word!=index+100u) return 3;
}
return 0;
}
}
namespace sample_258 {
alignas(16) static struct {uint8_t b[65536];} g_404000_bytes;
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_404000_bytes.b[312]);
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_404000_bytes.b[312]);
int32_t sub_4010E0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[312]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_40409C { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_40409C{37u};
    } catch (const eh_type_40409C &caught_0) {
        const uint8_t eh_read_24 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (caught_0.value + eh_read_24);
    }
}
int32_t sub_401180(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[312]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_40409C { uint32_t value; };
    struct eh_type_4040EC { uint32_t value; };
    struct eh_type_4040C4 : eh_type_4040EC {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_40409C{31u};
            } catch (const eh_type_40409C &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_4040C4{eh_type_4040EC{11u}};
                    } catch (const eh_type_4040EC &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_4012C0(void) {
    struct eh_type_40409C { uint32_t value; };
    try {
        try {
            throw eh_type_40409C{42u};
        } catch (const eh_type_40409C &) {
            throw;
        }
    } catch (const eh_type_40409C &caught_0) {
        return caught_0.value;
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4010E0(index)!=42u || *buffer_word!=index+100u) return 3;
}
*nested_word=0x12345678u;
if ((uint32_t)sub_401180(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_401180(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_4012C0()!=42u) return 4;
return 0;
}
}
namespace sample_312 {
alignas(16) static struct {uint8_t b[65536];} g_405000_bytes;
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_405000_bytes.b[248]);
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_405000_bytes.b[248]);
int32_t sub_4011B0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[248]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405060 { uint32_t value; };
    struct eh_type_4050B0 { uint32_t value; };
    struct eh_type_405088 : eh_type_4050B0 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_405060{31u};
            } catch (const eh_type_405060 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_405088{eh_type_4050B0{11u}};
                    } catch (const eh_type_4050B0 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_401340(void) {
    struct eh_type_405060 { uint32_t value; };
    try {
        try {
            throw eh_type_405060{42u};
        } catch (const eh_type_405060 &) {
            throw;
        }
    } catch (const eh_type_405060 &caught_0) {
        return caught_0.value;
    }
}
int32_t sub_4013F0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[248]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405060 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_405060{37u};
    } catch (const eh_type_405060 &caught_0) {
        const uint8_t eh_read_25 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (eh_read_25 + caught_0.value);
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
*nested_word=0x12345678u;
if ((uint32_t)sub_4011B0(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_4011B0(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_401340()!=42u) return 4;
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4013F0(index)!=42u || *buffer_word!=index+100u) return 3;
}
return 0;
}
}
namespace sample_318 {
alignas(16) static struct {uint8_t b[65536];} g_404000_bytes;
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_404000_bytes.b[248]);
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_404000_bytes.b[248]);
int32_t sub_4010E0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[248]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404060 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_404060{37u};
    } catch (const eh_type_404060 &caught_0) {
        const uint8_t eh_read_24 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (caught_0.value + eh_read_24);
    }
}
int32_t sub_401190(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[248]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404060 { uint32_t value; };
    struct eh_type_4040B0 { uint32_t value; };
    struct eh_type_404088 : eh_type_4040B0 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_404060{31u};
            } catch (const eh_type_404060 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_404088{eh_type_4040B0{11u}};
                    } catch (const eh_type_4040B0 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_4012E0(void) {
    struct eh_type_404060 { uint32_t value; };
    try {
        try {
            throw eh_type_404060{42u};
        } catch (const eh_type_404060 &) {
            throw;
        }
    } catch (const eh_type_404060 &caught_0) {
        return caught_0.value;
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4010E0(index)!=42u || *buffer_word!=index+100u) return 3;
}
*nested_word=0x12345678u;
if ((uint32_t)sub_401190(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_401190(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_4012E0()!=42u) return 4;
return 0;
}
}
namespace sample_324 {
alignas(16) static struct {uint8_t b[65536];} g_405000_bytes;
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_405000_bytes.b[288]);
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_405000_bytes.b[288]);
int32_t sub_4011B0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[288]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405088 { uint32_t value; };
    struct eh_type_4050D8 { uint32_t value; };
    struct eh_type_4050B0 : eh_type_4050D8 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_405088{31u};
            } catch (const eh_type_405088 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_4050B0{eh_type_4050D8{11u}};
                    } catch (const eh_type_4050D8 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_401330(void) {
    struct eh_type_405088 { uint32_t value; };
    try {
        try {
            throw eh_type_405088{42u};
        } catch (const eh_type_405088 &) {
            throw;
        }
    } catch (const eh_type_405088 &caught_0) {
        return caught_0.value;
    }
}
int32_t sub_4013E0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_405000_bytes.b[288]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_405088 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_405088{37u};
    } catch (const eh_type_405088 &caught_0) {
        const uint8_t eh_read_25 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (eh_read_25 + caught_0.value);
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
*nested_word=0x12345678u;
if ((uint32_t)sub_4011B0(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_4011B0(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_401330()!=42u) return 4;
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4013E0(index)!=42u || *buffer_word!=index+100u) return 3;
}
return 0;
}
}
namespace sample_330 {
alignas(16) static struct {uint8_t b[65536];} g_404000_bytes;
static volatile uint32_t *buffer_word=(volatile uint32_t *)(&g_404000_bytes.b[288]);
static volatile uint32_t *nested_word=(volatile uint32_t *)(&g_404000_bytes.b[288]);
int32_t sub_4010E0(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[288]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404088 { uint32_t value; };
    volatile uint8_t eh_buffer[64] = {0};
    eh_buffer[((uint32_t)arg0 & 63u)] = 5;
    try {
        eh_cleanup eh_local_1{eh_word, 100u};
        throw eh_type_404088{37u};
    } catch (const eh_type_404088 &caught_0) {
        const uint8_t eh_read_24 = eh_buffer[((uint32_t)arg0 & 63u)];
        return (caught_0.value + eh_read_24);
    }
}
int32_t sub_401180(int32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(&g_404000_bytes.b[288]);
    struct eh_cleanup {
        volatile uint32_t *word;
        uint32_t delta;
        ~eh_cleanup() { *word = *word + delta; }
    };
    struct eh_type_404088 { uint32_t value; };
    struct eh_type_4040D8 { uint32_t value; };
    struct eh_type_4040B0 : eh_type_4040D8 {};
    *eh_word = 0u;
    if ((uint32_t)arg0 == 7u) {
        try {
            try {
                eh_cleanup eh_local_3{eh_word, 10u};
                throw eh_type_404088{31u};
            } catch (const eh_type_404088 &caught_2) {
                if (caught_2.value == 31u) {
                    try {
                        throw eh_type_4040B0{eh_type_4040D8{11u}};
                    } catch (const eh_type_4040D8 &caught_5) {
                        *eh_word = *eh_word + 1u;
                        return (caught_5.value + caught_2.value);
                    }
                } else {
                    *eh_word = *eh_word + 1u;
                    return 4294967096u;
                }
            }
        } catch (...) {
            *eh_word = *eh_word + 1u;
            return 4294966996u;
        }
    } else {
        *eh_word = *eh_word + 10u;
        *eh_word = *eh_word + 1u;
        return 4294967196u;
    }
}
int32_t sub_4012C0(void) {
    struct eh_type_404088 { uint32_t value; };
    try {
        try {
            throw eh_type_404088{42u};
        } catch (const eh_type_404088 &) {
            throw;
        }
    } catch (const eh_type_404088 &caught_0) {
        return caught_0.value;
    }
}
int test(){
int selectors[]={-2147483647-1,-1,0,6,8,31,2147483647};
unsigned indices[]={0u,1u,13u,31u,63u,64u,127u,128u,0x80000000u,0xffffffffu};
for (unsigned index : indices) {
    *buffer_word = index;
    if ((uint32_t)sub_4010E0(index)!=42u || *buffer_word!=index+100u) return 3;
}
*nested_word=0x12345678u;
if ((uint32_t)sub_401180(7)!=42u || *nested_word!=11u) return 1;
for (int selector : selectors) {
    *nested_word = 547u;
    if ((uint32_t)sub_401180(selector) != (uint32_t)-100 || *nested_word!=11u) return 2;
}
if ((uint32_t)sub_4012C0()!=42u) return 4;
return 0;
}
}
int main(){
if (sample_75::test()) return 75;
if (sample_81::test()) return 81;
if (sample_144::test()) return 144;
if (sample_150::test()) return 150;
if (sample_156::test()) return 156;
if (sample_162::test()) return 162;
if (sample_240::test()) return 240;
if (sample_246::test()) return 246;
if (sample_252::test()) return 252;
if (sample_258::test()) return 258;
if (sample_312::test()) return 312;
if (sample_318::test()) return 318;
if (sample_324::test()) return 324;
if (sample_330::test()) return 330;
return 0;
}
