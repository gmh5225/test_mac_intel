// Extracted from the public MIT-licensed NeverSight/testbins ABI probes.
#include <stdint.h>
extern "C" unsigned char p144_image[65536];
#define unk_400000 p144_image
#define sub_4011B0 p144_real_sub_4011B0
extern "C" {
uint32_t sub_4011B0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20656);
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
}
#undef sub_4011B0
#define sub_401340 p144_real_sub_401340
extern "C" {
uint32_t sub_401340() {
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
}
#undef sub_401340
#define sub_4013F0 p144_real_sub_4013F0
extern "C" {
uint32_t sub_4013F0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20656);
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
}
#undef sub_4013F0
#undef unk_400000
extern "C" unsigned char p145_image[65536];
#define unk_400000 p145_image
#undef unk_400000
extern "C" unsigned char p150_image[65536];
#define unk_400000 p150_image
#define sub_401190 p150_real_sub_401190
extern "C" {
uint32_t sub_401190(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16560);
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
}
#undef sub_401190
#define sub_4012E0 p150_real_sub_4012E0
extern "C" {
uint32_t sub_4012E0() {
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
}
#undef sub_4012E0
#define sub_4010D0 p150_real_sub_4010D0
extern "C" {
uint32_t sub_4010D0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16560);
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
}
#undef sub_4010D0
#undef unk_400000
extern "C" unsigned char p151_image[65536];
#define unk_400000 p151_image
#undef unk_400000
extern "C" unsigned char p156_image[65536];
#define unk_400000 p156_image
#define sub_4011B0 p156_real_sub_4011B0
extern "C" {
uint32_t sub_4011B0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20664);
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
}
#undef sub_4011B0
#define sub_401330 p156_real_sub_401330
extern "C" {
uint32_t sub_401330() {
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
}
#undef sub_401330
#define sub_4013E0 p156_real_sub_4013E0
extern "C" {
uint32_t sub_4013E0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20664);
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
}
#undef sub_4013E0
#undef unk_400000
extern "C" unsigned char p157_image[65536];
#define unk_400000 p157_image
#undef unk_400000
extern "C" unsigned char p162_image[65536];
#define unk_400000 p162_image
#define sub_401170 p162_real_sub_401170
extern "C" {
uint32_t sub_401170(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16568);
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
}
#undef sub_401170
#define sub_4012B0 p162_real_sub_4012B0
extern "C" {
uint32_t sub_4012B0() {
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
}
#undef sub_4012B0
#define sub_4010D0 p162_real_sub_4010D0
extern "C" {
uint32_t sub_4010D0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16568);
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
}
#undef sub_4010D0
#undef unk_400000
extern "C" unsigned char p163_image[65536];
#define unk_400000 p163_image
#undef unk_400000
extern "C" unsigned char p240_image[65536];
#define unk_400000 p240_image
#define sub_4011B0 p240_real_sub_4011B0
extern "C" {
uint32_t sub_4011B0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20736);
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
}
#undef sub_4011B0
#define sub_401340 p240_real_sub_401340
extern "C" {
uint32_t sub_401340() {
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
}
#undef sub_401340
#define sub_4013F0 p240_real_sub_4013F0
extern "C" {
uint32_t sub_4013F0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20736);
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
}
#undef sub_4013F0
#undef unk_400000
extern "C" unsigned char p241_image[65536];
#define unk_400000 p241_image
#undef unk_400000
extern "C" unsigned char p246_image[65536];
#define unk_400000 p246_image
#define sub_401190 p246_real_sub_401190
extern "C" {
uint32_t sub_401190(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16640);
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
}
#undef sub_401190
#define sub_4012E0 p246_real_sub_4012E0
extern "C" {
uint32_t sub_4012E0() {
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
}
#undef sub_4012E0
#define sub_4010E0 p246_real_sub_4010E0
extern "C" {
uint32_t sub_4010E0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16640);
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
}
#undef sub_4010E0
#undef unk_400000
extern "C" unsigned char p247_image[65536];
#define unk_400000 p247_image
#undef unk_400000
extern "C" unsigned char p252_image[65536];
#define unk_400000 p252_image
#define sub_4011B0 p252_real_sub_4011B0
extern "C" {
uint32_t sub_4011B0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20792);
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
}
#undef sub_4011B0
#define sub_401330 p252_real_sub_401330
extern "C" {
uint32_t sub_401330() {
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
}
#undef sub_401330
#define sub_4013E0 p252_real_sub_4013E0
extern "C" {
uint32_t sub_4013E0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20792);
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
}
#undef sub_4013E0
#undef unk_400000
extern "C" unsigned char p253_image[65536];
#define unk_400000 p253_image
#undef unk_400000
extern "C" unsigned char p258_image[65536];
#define unk_400000 p258_image
#define sub_401180 p258_real_sub_401180
extern "C" {
uint32_t sub_401180(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16696);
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
}
#undef sub_401180
#define sub_4012C0 p258_real_sub_4012C0
extern "C" {
uint32_t sub_4012C0() {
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
}
#undef sub_4012C0
#define sub_4010E0 p258_real_sub_4010E0
extern "C" {
uint32_t sub_4010E0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16696);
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
}
#undef sub_4010E0
#undef unk_400000
extern "C" unsigned char p259_image[65536];
#define unk_400000 p259_image
#undef unk_400000
extern "C" unsigned char p312_image[65536];
#define unk_400000 p312_image
#define sub_4011B0 p312_real_sub_4011B0
extern "C" {
uint32_t sub_4011B0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20728);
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
}
#undef sub_4011B0
#define sub_401340 p312_real_sub_401340
extern "C" {
uint32_t sub_401340() {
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
}
#undef sub_401340
#define sub_4013F0 p312_real_sub_4013F0
extern "C" {
uint32_t sub_4013F0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20728);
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
}
#undef sub_4013F0
#undef unk_400000
extern "C" unsigned char p313_image[65536];
#define unk_400000 p313_image
#undef unk_400000
extern "C" unsigned char p318_image[65536];
#define unk_400000 p318_image
#define sub_401190 p318_real_sub_401190
extern "C" {
uint32_t sub_401190(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16632);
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
}
#undef sub_401190
#define sub_4012E0 p318_real_sub_4012E0
extern "C" {
uint32_t sub_4012E0() {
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
}
#undef sub_4012E0
#define sub_4010E0 p318_real_sub_4010E0
extern "C" {
uint32_t sub_4010E0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16632);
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
}
#undef sub_4010E0
#undef unk_400000
extern "C" unsigned char p319_image[65536];
#define unk_400000 p319_image
#undef unk_400000
extern "C" unsigned char p324_image[65536];
#define unk_400000 p324_image
#define sub_4011B0 p324_real_sub_4011B0
extern "C" {
uint32_t sub_4011B0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20768);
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
}
#undef sub_4011B0
#define sub_401330 p324_real_sub_401330
extern "C" {
uint32_t sub_401330() {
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
}
#undef sub_401330
#define sub_4013E0 p324_real_sub_4013E0
extern "C" {
uint32_t sub_4013E0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 20768);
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
}
#undef sub_4013E0
#undef unk_400000
extern "C" unsigned char p325_image[65536];
#define unk_400000 p325_image
#undef unk_400000
extern "C" unsigned char p330_image[65536];
#define unk_400000 p330_image
#define sub_401180 p330_real_sub_401180
extern "C" {
uint32_t sub_401180(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16672);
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
}
#undef sub_401180
#define sub_4012C0 p330_real_sub_4012C0
extern "C" {
uint32_t sub_4012C0() {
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
}
#undef sub_4012C0
#define sub_4010E0 p330_real_sub_4010E0
extern "C" {
uint32_t sub_4010E0(uint32_t arg0) {
    volatile uint32_t *eh_word = (volatile uint32_t *)(unk_400000 + 16672);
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
}
#undef sub_4010E0
#undef unk_400000
extern "C" unsigned char p331_image[65536];
#define unk_400000 p331_image
#undef unk_400000
