#include <stdint.h>

/* Scalars are read and written through plain pointer casts at any address:
   build for a target with unaligned access, with -fno-strict-aliasing. */

extern unsigned char neverd_code_sub_1400013D4[] __asm__("sub_1400013D4");
extern unsigned char neverd_code_sub_1400015D0[] __asm__("sub_1400015D0");
extern unsigned char neverd_code_sub_1400015E0[] __asm__("sub_1400015E0");
extern unsigned char neverd_code_sub_140001640[] __asm__("sub_140001640");
extern unsigned char neverd_code_sub_1400016F8[] __asm__("sub_1400016F8");
extern unsigned char neverd_code_sub_140001718[] __asm__("sub_140001718");
extern unsigned char neverd_code_sub_1400021C4[] __asm__("sub_1400021C4");
void sub_140001114(int64_t, int64_t);
uint64_t sub_140001128(int64_t, int64_t);
void sub_14000116C(int64_t, int64_t);
uint64_t sub_140001180(int64_t, int64_t);
uint64_t sub_14000119C(int64_t, int64_t);
void sub_140001384(void*, void*);
void sub_1400013A0(void*, void*);
void sub_1400013B8(void);
extern int64_t _CxxThrowException(int64_t, int64_t) __attribute__((noreturn));
extern int sub_140001348();
extern int sub_140001350();
extern int64_t sub_140001368();

/* neverd.image: 0x140004138 */
uint32_t unk_140004138;
union g_140003000_bytes_words { uintptr_t w[512]; unsigned char b[4096]; };
extern union g_140003000_bytes_words g_140003000_bytes;
/* neverd.image: 0x140003000 .. 0x140003FFC */
union g_140003000_bytes_words g_140003000_bytes = { .w = {
  (uintptr_t)&g_140003000_bytes.b[16], (uintptr_t)&neverd_code_sub_1400013D4, 0x1ull, 0x406000000000ull, 0x301000003028ull, 0, 0x303800000002ull, 0x307000003050ull,
  0, 0, 0x100004060ull, 0xFFFFFFFF00000000ull, 0x4000000000ull, 0x3028ull, 0x4030ull, 0xFFFFFFFF00000000ull,
  0x4000000000ull, 0x3090ull, 0, 0x30A000000001ull, 0x3070ull, (uintptr_t)&g_140003000_bytes.b[192], (uintptr_t)&neverd_code_sub_1400013D4, 0,
  0x1ull, 0x403000000000ull, 0x30C000003090ull, (uintptr_t)&g_140003000_bytes.b[576], (uintptr_t)&neverd_code_sub_1400015E0, 0x140004150ull, 0x1400041F0ull, 0,
  0x140ull, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0x1400040C0ull, 0, 0, (uintptr_t)&g_140003000_bytes.b[816], (uintptr_t)&g_140003000_bytes.b[824],
  0, 0, 0x100ull, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, (uintptr_t)&g_140003000_bytes.b[832], (uintptr_t)&g_140003000_bytes.b[840],
  0x1ull, 0x411800000000ull, 0x324000003268ull, 0, 0, 0, 0x328000000001ull, 0,
  0x3290ull, 0, 0x4118ull, 0xFFFFFFFF00000000ull, 0x4000000000ull, 0x3268ull, 0, 0x70204845202B2B43ull,
  0x7361702065626F72ull, 0x646573ull, 0x70204845202B2B43ull, 0x6961662065626F72ull, 0x73656E203A64656Cull, 0x632064253D646574ull, 0x3D7370756E61656Cull, 0x6874657220646C25ull,
  0x672064253D776F72ull, 0x253D646564726175ull, 0xA64ull, 0x3D96E6ADull, 0x10ull, 0, 0x140001D58ull, (uintptr_t)&neverd_code_sub_1400015D0,
  0, (uintptr_t)&neverd_code_sub_1400021C4, 0, (uintptr_t)&neverd_code_sub_140001718, 0, 0, (uintptr_t)&neverd_code_sub_140001640, (uintptr_t)&neverd_code_sub_1400016F8,
  0, 0, 0, 0, 0, 0x3448ull, 0x3A5000000000ull, 0x3488000035C0ull,
  0, 0x360000003A5Dull, 0x34C0ull, 0x3A6E00000000ull, 0x34F000003638ull, 0, 0x366800003A8Eull, 0x3588ull,
  0x3AB000000000ull, 0x359800003700ull, 0, 0x371000003ACFull, 0x35A8ull, 0x3AF000000000ull, 0x3720ull, 0,
  0, 0x3738ull, 0x374Eull, 0x3764ull, 0x3778ull, 0x3792ull, 0x37A8ull, 0x37C2ull,
  0, 0x37E0ull, 0x37F6ull, 0x380Eull, 0x3824ull, 0x383Aull, 0x3858ull, 0,
  0x3862ull, 0x3874ull, 0x3884ull, 0x389Eull, 0x38ACull, 0, 0x38B4ull, 0x38C2ull,
  0x38D0ull, 0x38DAull, 0x38E4ull, 0x38FEull, 0x390Cull, 0x3914ull, 0x3936ull, 0x3958ull,
  0x3974ull, 0x3980ull, 0x398Eull, 0x39AAull, 0x39D8ull, 0x39EAull, 0x39FAull, 0x3A02ull,
  0, 0x3A0Eull, 0, 0x3A22ull, 0, 0x3A38ull, 0x3A48ull, 0,
  0x3738ull, 0x374Eull, 0x3764ull, 0x3778ull, 0x3792ull, 0x37A8ull, 0x37C2ull, 0,
  0x37E0ull, 0x37F6ull, 0x380Eull, 0x3824ull, 0x383Aull, 0x3858ull, 0, 0x3862ull,
  0x3874ull, 0x3884ull, 0x389Eull, 0x38ACull, 0, 0x38B4ull, 0x38C2ull, 0x38D0ull,
  0x38DAull, 0x38E4ull, 0x38FEull, 0x390Cull, 0x3914ull, 0x3936ull, 0x3958ull, 0x3974ull,
  0x3980ull, 0x398Eull, 0x39AAull, 0x39D8ull, 0x39EAull, 0x39FAull, 0x3A02ull, 0,
  0x3A0Eull, 0, 0x3A22ull, 0, 0x3A38ull, 0x3A48ull, 0, 0x7275437465470242ull,
  0x636F7250746E6572ull, 0x246006449737365ull, 0x6572727543746547ull, 0x646165726854746Eull, 0x654702A500006449ull, 0x48656C75646F4D74ull, 0x57656C646E61ull, 0x737953746547031Aull,
  0x41656D69546D6574ull, 0x6D6954656C694673ull, 0x74696E49039A0065ull, 0x4C53657A696C6169ull, 0x64616548747369ull, 0x5079726575510481ull, 0x6E616D726F667265ull, 0x65746E756F436563ull,
  0x5574655305B60072ull, 0x64656C646E61686Eull, 0x6F69747065637845ull, 0x7265746C69466Eull, 0x68547878435F0001ull, 0x7065637845776F72ull, 0x800006E6F6974ull, 0x636570735F435F5Full,
  0x6E61685F63696669ull, 0xE000072656C64ull, 0x6172467878435F5Full, 0x656C646E6148656Dull, 0x5F5F001B00003372ull, 0x5F746E6572727563ull, 0x6F69747065637865ull, 0x75635F5F001C006Eull,
  0x78655F746E657272ull, 0x5F6E6F6974706563ull, 0x747865746E6F63ull, 0x7970636D656D003Bull, 0x63615F5F00000000ull, 0x665F626F695F7472ull, 0x5F5F000100636E75ull, 0x6F6D6D6F635F5F70ull,
  0x5F5F000300006564ull, 0x6F635F6F69647473ull, 0x7066765F6E6F6D6Dull, 0x540066746E6972ull, 0x6F6D665F7465735Full, 0x7570009300006564ull, 0x5F5F000400007374ull, 0x636772615F5F5F70ull,
  0x5F705F5F00050000ull, 0x766772615F5Full, 0x6978655F635F0015ull, 0x7865635F00160074ull, 0x635F001800007469ull, 0x6572756769666E6Full, 0x5F776F7272616E5Full, 0x1E000076677261ull,
  0x6574615F7472635Full, 0x655F002300746978ull, 0x675F002800746978ull, 0x6974696E695F7465ull, 0x6F7272616E5F6C61ull, 0x6F7269766E655F77ull, 0x3300746E656D6Eull, 0x6C616974696E695Full,
  0x7272616E5F657A69ull, 0x7269766E655F776Full, 0x746E656D6E6Full, 0x6974696E695F0034ull, 0x6E6F5F657A696C61ull, 0x6261745F74697865ull, 0x695F00360000656Cull, 0x6D72657474696Eull,
  0x7474696E695F0037ull, 0x3C00655F6D7265ull, 0x657473696765725Full, 0x746978656E6F5F72ull, 0x6F6974636E75665Full, 0x6765725F003D006Eull, 0x68745F7265747369ull, 0x636F6C5F64616572ull,
  0x615F6578655F6C61ull, 0x61635F7469786574ull, 0x6B6361626C6Cull, 0x665F6865735F0040ull, 0x78655F7265746C69ull, 0x7465735F00420065ull, 0x7079745F7070615Full, 0x7469786500550065ull,
  0x6D72657400670000ull, 0x9006574616E69ull, 0x6573757465735F5Full, 0x7272656874616D72ull, 0x6E6F635F00080000ull, 0x6165726874676966ull, 0x656C61636F6C64ull, 0x6E5F7465735F0016ull,
  0x65646F6D5F7765ull, 0x656572660018ull, 0x32334C454E52454Bull, 0x524356006C6C642Eull, 0x3431454D49544E55ull, 0x7061006C6C642E30ull, 0x6E69772D736D2D69ull, 0x6474732D7472632Dull,
  0x2D312D316C2D6F69ull, 0x7061006C6C642E30ull, 0x6E69772D736D2D69ull, 0x6E75722D7472632Dull, 0x2D316C2D656D6974ull, 0x6C6C642E302D31ull, 0x772D736D2D697061ull, 0x6D2D7472632D6E69ull,
  0x312D316C2D687461ull, 0x61006C6C642E302Dull, 0x69772D736D2D6970ull, 0x6F6C2D7472632D6Eull, 0x2D316C2D656C6163ull, 0x6C6C642E302D31ull, 0x772D736D2D697061ull, 0x682D7472632D6E69ull,
  0x312D316C2D706165ull, 0x6C6C642E302Dull, 0, 0, 0, 0, 0x400000000000ull, 0xFFFFFFFF00000000ull,
  0x400000000ull, 0, 0x3B3000000001ull, 0, 0x3B5000000000ull, 0, 0x406000000000ull, 0xFFFFFFFF00000000ull,
  0x1000000000ull, 0x1384ull, 0x403000000000ull, 0xFFFFFFFF00000000ull, 0x1000000000ull, 0x13A0ull, 0x3B7000000002ull, 0x3B90ull,
  0x13B800000000ull, 0x3BB000000000ull, 0x64808E210B0001Bull, 0x2080E3E3E3E4ull, 0x820000500003C28ull, 0x8500011E3E3E481ull, 0xE3E3E48100000009ull, 0x3C2800002080ull,
  0xE3E3E48108200005ull, 0xE3E3E48108300007ull, 0x3C2800002080ull, 0xE3E3E4810830000Bull, 0x3C2800002080ull, 0x819930522ull, 0x300003C50ull, 0x800003C90ull,
  0xFFFFFFF000003D08ull, 0x100000000ull, 0xFFFFFFFFull, 0x116C00000000ull, 0x1ull, 0x111400000002ull, 0x1ull, 0x4ull,
  0x4ull, 0xFFFFFFFFull, 0x300000002ull, 0x100000006ull, 0x500003CCCull, 0x600000005ull, 0x3CE000000001ull, 0x600000000ull,
  0x100000007ull, 0x800003CF4ull, 0xFFFFFFC800004000ull, 0x1128ull, 0x403000000008ull, 0x119CFFFFFFB0ull, 0x4000000000ull, 0,
  0x1180ull, 0xFFFFFFFF000010A8ull, 0x3000010E8ull, 0xFFFFFFFF000010F4ull, 0x400001128ull, 0x50000115Cull, 0x400001168ull, 0x700001180ull,
  0x60000119Cull, 0x44404E210B00010ull, 0x2080E3E3E3E4ull, 0x830000800003D7Cull, 0x2080E3E3E481ull, 0x810000500003D7Cull, 0x2080E3E3E481ull, 0x1993052200003D7Cull,
  0x3DA400000004ull, 0x3DC400000002ull, 0x3E1400000005ull, 0xFFFFFFF0ull, 0xFFFFFFFF00000001ull, 0, 0, 0xFFFFFFFF00000000ull,
  0x100000000ull, 0x200000001ull, 0x3DEC00000001ull, 0x200000000ull, 0x100000003ull, 0x800003E00ull, 0x4000ull, 0x1228ull,
  0x400000000008ull, 0x1208FFFFFFD0ull, 0x11C800000000ull, 0x11E8FFFFFFFFull, 0x11F400000001ull, 0x1208FFFFFFFFull, 0x122800000003ull, 0x10B0001F00000002ull,
  0xE3E3E3E4094E0EE2ull, 0x3E6800002080ull, 0xE3E3E48108200005ull, 0xE3E3E48108300009ull, 0x3E6800002080ull, 0x319930522ull, 0x100003E90ull, 0x400003EA8ull,
  0xFFFFFFF000003ED0ull, 0x100000000ull, 0xFFFFFFFFull, 0x12B800000000ull, 0xFFFFFFFFull, 0x100000000ull, 0x100000002ull, 0x800003EBCull,
  0xFFFFFF8000004000ull, 0x12CCull, 0xFFFFFFFF0000123Cull, 0x100001294ull, 0xFFFFFFFF000012A0ull, 0x2000012CCull, 0x2D0C3D210200016ull, 0x1020000AE3E3E405ull,
  0xE3E3E3E401D4C1D2ull, 0x40000508400006ull, 0x800000B0000E4E4ull, 0x1040002D00E483E1ull, 0x1D481E100400026ull, 0x10500067E3E3E4FCull, 0x82D083E100400059ull, 0x2074E3E4FC24ull,
  0x176800000002ull, 0x200400001884ull, 0x18C000001884ull, 0x2004000018D0ull, 0x840000C00001884ull, 0xE3E4FC8100000008ull, 0xE4FC83E108700035ull, 0x100002074ull,
  0x1A3C00001984ull, 0x1A3C00002034ull, 0x80840000Dull, 0x10400018E3E4FC81ull, 0xFC2281E100400012ull, 0x1040002AE3E3E3E4ull, 0xFC2281E100400023ull, 0x10400023E3E3E3E4ull,
  0xFC2281E100400015ull, 0x8000010E3E3E3E4ull, 0x800000D000000E4ull, 0x8000012000000E4ull, 0x8100011000000E4ull, 0x1500000000E4ull, 0x800000100000000ull, 0xE4ull
} };

#ifndef NEVERD_EH_MSVC_H
#define NEVERD_EH_MSVC_H
#include <stdint.h>
#define NEVERD_EH_MSVC_NONE 0
#define NEVERD_EH_MSVC_FUNCLET 1
#define NEVERD_EH_MSVC_DESTROY 2
#define NEVERD_EH_MSVC_DESTROY_POINTER 3
typedef struct neverd_eh_msvc_unwind {
    intptr_t to_state;
    intptr_t kind;
    void (*action)(void);
    intptr_t object;
} neverd_eh_msvc_unwind;
typedef struct neverd_eh_msvc_handler {
    intptr_t adjectives;
    const char *type;
    intptr_t object;
    uintptr_t (*block)(uintptr_t unused, uintptr_t frame);
    uintptr_t continuations[2];
    intptr_t continuation_count;
} neverd_eh_msvc_handler;
typedef struct neverd_eh_msvc_try {
    intptr_t low, high, catch_high;
    const neverd_eh_msvc_handler *handlers;
    intptr_t count;
} neverd_eh_msvc_try;
typedef struct neverd_eh_msvc_function {
    const neverd_eh_msvc_unwind *unwind;
    intptr_t states;
    const neverd_eh_msvc_try *tries;
    intptr_t try_count;
} neverd_eh_msvc_function;
int neverd_eh_msvc_invoke(void (*thunk)(void *), void *context,
                          const neverd_eh_msvc_function *function,
                          intptr_t state, intptr_t floor, void *frame,
                          uintptr_t *continuation);
typedef struct neverd_eh_msvc_catchable {
    uint32_t properties;
    const char *type;
    int32_t offset, vbtable, vbentry;
    int32_t size;
    void (*copy)(void);
} neverd_eh_msvc_catchable;
typedef struct neverd_eh_msvc_throw {
    uint32_t attributes;
    void (*destroy)(void);
    const neverd_eh_msvc_catchable *types;
    intptr_t count;
    void *built;
} neverd_eh_msvc_throw;
void *neverd_eh_msvc_throw_info(neverd_eh_msvc_throw *info);
#endif
static const neverd_eh_msvc_catchable sub_1400010A8_eh_throw_140003B58_types[] = {{0x0, ".?AUProbeError@?A0xC08A1B2F@@", 0, -1, 0, 4, 0}};
static neverd_eh_msvc_throw sub_1400010A8_eh_throw_140003B58 = {0x0, 0, sub_1400010A8_eh_throw_140003B58_types, 1, 0};
static const neverd_eh_msvc_unwind sub_1400010A8_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {0, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_14000116C, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {2, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001114, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {4, NEVERD_EH_MSVC_NONE, 0, 0}, {4, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}};
static const neverd_eh_msvc_handler sub_1400010A8_eh_try_0[] = {{0x8, ".?AUProbeError@?A0xC08A1B2F@@", -56, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001128, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400010A8_eh_try_1[] = {{0x8, ".?AUProbeBase@?A0xC08A1B2F@@", -80, (uintptr_t (*)(uintptr_t, uintptr_t))sub_14000119C, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_1400010A8_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001180, {0, 0}, 0}};
static const neverd_eh_msvc_try sub_1400010A8_eh_tries[] = {{2, 3, 6, sub_1400010A8_eh_try_0, 1}, {5, 5, 6, sub_1400010A8_eh_try_1, 1}, {0, 6, 7, sub_1400010A8_eh_try_2, 1}};
static const neverd_eh_msvc_function sub_1400010A8_eh = {sub_1400010A8_eh_unwind, 8, sub_1400010A8_eh_tries, 3};
struct sub_1400010A8_eh_call_1 {
    uint64_t a0;
};
static void sub_1400010A8_eh_call_1(void *context)
{
    struct sub_1400010A8_eh_call_1 *call = context;
    (void)call;
    _CxxThrowException(call->a0, (uintptr_t)neverd_eh_msvc_throw_info(&sub_1400010A8_eh_throw_140003B58));
}
/* neverd.entry: 0x1400010A8 */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x1400010A8, 0x140001114), unwind=0x140003BD0
 * highir.structured_regions=4, fallback_regions=1
 * cxx.format=fh3, states=8, try_blocks=3, ip_states=8
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x14000116C
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=2, kind=direct, action=0x140001114
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=4, kind=none
 * cxx.unwind[6]: to_state=4, kind=none
 * cxx.unwind[7]: to_state=-1, kind=none
 * cxx.try[0]: states=2..3, catch_high=6, handlers=1
 *   catch[0]: type=0x140004000, handler=0x140001128, adjectives=0x8, object_offset=-56, parent_frame_offset=0
 * cxx.try[1]: states=5..5, catch_high=6, handlers=1
 *   catch[0]: type=0x140004030, handler=0x14000119C, adjectives=0x8, object_offset=-80, parent_frame_offset=0
 * cxx.try[2]: states=0..6, catch_high=7, handlers=1
 *   catch[0]: type=0x0, handler=0x140001180, adjectives=0x40, object_offset=0, parent_frame_offset=0
 * cxx.ip_state[0]: ip=0x1400010A8, state=-1
 * cxx.ip_state[1]: ip=0x1400010E8, state=3
 * cxx.ip_state[2]: ip=0x1400010F4, state=-1
 * cxx.ip_state[3]: ip=0x140001128, state=4
 * cxx.ip_state[4]: ip=0x14000115C, state=5
 * cxx.ip_state[5]: ip=0x140001168, state=4
 * cxx.ip_state[6]: ip=0x140001180, state=7
 * cxx.ip_state[7]: ip=0x14000119C, state=6
 */
int32_t sub_1400010A8(void) {
    _Alignas(16) struct frame_1400010A8 {
        uint8_t gap0[108];
        uint32_t var_m54;
        uint8_t gap70[36];
        uint8_t var_m2C[4];
        uint8_t var_m28[4];
        uint8_t var_m24[20];
        uint64_t var_m10;
        uint8_t gapB8[8];
    } stack_storage;
    stack_storage.var_m10 = -2;
    unk_140004138 = 0;
    sub_140001348((uintptr_t)&stack_storage.var_m24, (uint64_t)1);
    sub_140001348((uintptr_t)&stack_storage.var_m28, (uint64_t)10);
    sub_140001348((uintptr_t)&stack_storage.var_m2C, (uint64_t)0x1F);
    /* C++ try region [0x1400010E8, 0x1400010F4): its calls pass their states to neverd_eh_msvc_invoke */
    {
        /* C++ try region [0x1400010E8, 0x1400010F4): its calls pass their states to neverd_eh_msvc_invoke */
        {
            /* C++ try region [0x1400010E8, 0x1400010F4): its calls pass their states to neverd_eh_msvc_invoke */
            {
                /* C++ try region [0x1400010E8, 0x1400010F4): its calls pass their states to neverd_eh_msvc_invoke */
                {
                    {
                        struct sub_1400010A8_eh_call_1 neverd_eh_call = {.a0 = (uintptr_t)&stack_storage.var_m2C};
                        uintptr_t neverd_eh_continuation;
                        if (neverd_eh_msvc_invoke(sub_1400010A8_eh_call_1, &neverd_eh_call, &sub_1400010A8_eh, 3, -1, (void *)((uint8_t *)&stack_storage + 192), &neverd_eh_continuation)) {
                            switch (neverd_eh_continuation) {
                            case 0x1400010F8: goto L_1400010F8;
                            case 0x140001104: goto L_140001104;
                            }
                            __builtin_trap(); /* a continuation the tables do not give */
                        }
                    }
                }
            }
        }
    }
L_1400010F8:
    ;
    sub_140001350((uintptr_t)&stack_storage.var_m24);
L_140001104: /* catch continuation: the runtime resumes here */
    ;
    return stack_storage.var_m54;
}

/* neverd.entry: 0x140001114 */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=none
 * code=[0x140001114, 0x140001128), unwind=0x140003BE4
 * highir.structured_regions=0, fallback_regions=0
 */
void sub_140001114(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_140001114 {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint64_t v3_0;

    v3_0 = (uint64_t)arg1 - 0x20;
    stack_storage.var_m10 = v3_0;
    sub_140001350(v3_0 - 8, arg1);
    return;
}

#ifndef NEVERD_EH_MSVC_H
#define NEVERD_EH_MSVC_H
#include <stdint.h>
#define NEVERD_EH_MSVC_NONE 0
#define NEVERD_EH_MSVC_FUNCLET 1
#define NEVERD_EH_MSVC_DESTROY 2
#define NEVERD_EH_MSVC_DESTROY_POINTER 3
typedef struct neverd_eh_msvc_unwind {
    intptr_t to_state;
    intptr_t kind;
    void (*action)(void);
    intptr_t object;
} neverd_eh_msvc_unwind;
typedef struct neverd_eh_msvc_handler {
    intptr_t adjectives;
    const char *type;
    intptr_t object;
    uintptr_t (*block)(uintptr_t unused, uintptr_t frame);
    uintptr_t continuations[2];
    intptr_t continuation_count;
} neverd_eh_msvc_handler;
typedef struct neverd_eh_msvc_try {
    intptr_t low, high, catch_high;
    const neverd_eh_msvc_handler *handlers;
    intptr_t count;
} neverd_eh_msvc_try;
typedef struct neverd_eh_msvc_function {
    const neverd_eh_msvc_unwind *unwind;
    intptr_t states;
    const neverd_eh_msvc_try *tries;
    intptr_t try_count;
} neverd_eh_msvc_function;
int neverd_eh_msvc_invoke(void (*thunk)(void *), void *context,
                          const neverd_eh_msvc_function *function,
                          intptr_t state, intptr_t floor, void *frame,
                          uintptr_t *continuation);
typedef struct neverd_eh_msvc_catchable {
    uint32_t properties;
    const char *type;
    int32_t offset, vbtable, vbentry;
    int32_t size;
    void (*copy)(void);
} neverd_eh_msvc_catchable;
typedef struct neverd_eh_msvc_throw {
    uint32_t attributes;
    void (*destroy)(void);
    const neverd_eh_msvc_catchable *types;
    intptr_t count;
    void *built;
} neverd_eh_msvc_throw;
void *neverd_eh_msvc_throw_info(neverd_eh_msvc_throw *info);
#endif
static const neverd_eh_msvc_catchable sub_140001128_eh_throw_140003BC0_types[] = {{0x0, ".?AUProbeDerived@?A0xC08A1B2F@@", 0, -1, 0, 16, (void (*)(void))sub_140001384}, {0x0, ".?AUProbeBase@?A0xC08A1B2F@@", 0, -1, 0, 16, (void (*)(void))sub_1400013A0}};
static neverd_eh_msvc_throw sub_140001128_eh_throw_140003BC0 = {0x0, (void (*)(void))sub_1400013B8, sub_140001128_eh_throw_140003BC0_types, 2, 0};
static const neverd_eh_msvc_unwind sub_140001128_eh_unwind[] = {{-1, NEVERD_EH_MSVC_NONE, 0, 0}, {0, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_14000116C, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {2, NEVERD_EH_MSVC_FUNCLET, (void (*)(void))sub_140001114, 0}, {1, NEVERD_EH_MSVC_NONE, 0, 0}, {4, NEVERD_EH_MSVC_NONE, 0, 0}, {4, NEVERD_EH_MSVC_NONE, 0, 0}, {-1, NEVERD_EH_MSVC_NONE, 0, 0}};
static const neverd_eh_msvc_handler sub_140001128_eh_try_0[] = {{0x8, ".?AUProbeError@?A0xC08A1B2F@@", -56, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001128, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_140001128_eh_try_1[] = {{0x8, ".?AUProbeBase@?A0xC08A1B2F@@", -80, (uintptr_t (*)(uintptr_t, uintptr_t))sub_14000119C, {0, 0}, 0}};
static const neverd_eh_msvc_handler sub_140001128_eh_try_2[] = {{0x0, 0, 0, (uintptr_t (*)(uintptr_t, uintptr_t))sub_140001180, {0, 0}, 0}};
static const neverd_eh_msvc_try sub_140001128_eh_tries[] = {{2, 3, 6, sub_140001128_eh_try_0, 1}, {5, 5, 6, sub_140001128_eh_try_1, 1}, {0, 6, 7, sub_140001128_eh_try_2, 1}};
static const neverd_eh_msvc_function sub_140001128_eh = {sub_140001128_eh_unwind, 8, sub_140001128_eh_tries, 3};
struct sub_140001128_eh_call_1 {
    int64_t a0;
};
static void sub_140001128_eh_call_1(void *context)
{
    struct sub_140001128_eh_call_1 *call = context;
    (void)call;
    sub_140001368(call->a0);
}
struct sub_140001128_eh_call_2 {
    int64_t a0;
};
static void sub_140001128_eh_call_2(void *context)
{
    struct sub_140001128_eh_call_2 *call = context;
    (void)call;
    _CxxThrowException(call->a0, (uintptr_t)neverd_eh_msvc_throw_info(&sub_140001128_eh_throw_140003BC0));
}
/* neverd.entry: 0x140001128 */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001128, 0x14000116C), unwind=0x140003BEC
 * highir.structured_regions=3, fallback_regions=1
 * cxx.format=fh3, states=8, try_blocks=3, ip_states=8
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x14000116C
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=2, kind=direct, action=0x140001114
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=4, kind=none
 * cxx.unwind[6]: to_state=4, kind=none
 * cxx.unwind[7]: to_state=-1, kind=none
 * cxx.try[0]: states=2..3, catch_high=6, handlers=1
 *   catch[0]: type=0x140004000, handler=0x140001128, adjectives=0x8, object_offset=-56, parent_frame_offset=0
 * cxx.try[1]: states=5..5, catch_high=6, handlers=1
 *   catch[0]: type=0x140004030, handler=0x14000119C, adjectives=0x8, object_offset=-80, parent_frame_offset=0
 * cxx.try[2]: states=0..6, catch_high=7, handlers=1
 *   catch[0]: type=0x0, handler=0x140001180, adjectives=0x40, object_offset=0, parent_frame_offset=0
 * cxx.ip_state[0]: ip=0x1400010A8, state=-1
 * cxx.ip_state[1]: ip=0x1400010E8, state=3
 * cxx.ip_state[2]: ip=0x1400010F4, state=-1
 * cxx.ip_state[3]: ip=0x140001128, state=4
 * cxx.ip_state[4]: ip=0x14000115C, state=5
 * cxx.ip_state[5]: ip=0x140001168, state=4
 * cxx.ip_state[6]: ip=0x140001180, state=7
 * cxx.ip_state[7]: ip=0x14000119C, state=6
 */
uint64_t sub_140001128(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_140001128 {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint64_t v3_0;

    /* C++ try region [0x140001128, 0x14000116C): its calls pass their states to neverd_eh_msvc_invoke */
    {
        /* C++ try region [0x140001128, 0x14000116C): its calls pass their states to neverd_eh_msvc_invoke */
        {
            v3_0 = (uint64_t)arg1 - 0x20;
            stack_storage.var_m10 = v3_0;
            if (*(int32_t *)(*(int64_t *)(v3_0 - 0x18)) != 0x1F) {
                *(uint32_t *)(v3_0 - 0x34) = 0xFFFFFF38;
L_140001144: /* catch continuation: the runtime resumes here */
                ;
                return 0x1400010F8;
            }
            {
                struct sub_140001128_eh_call_1 neverd_eh_call = {.a0 = __builtin_bit_cast(int64_t, v3_0 - 0x28)};
                uintptr_t neverd_eh_continuation;
                if (neverd_eh_msvc_invoke(sub_140001128_eh_call_1, &neverd_eh_call, &sub_140001128_eh, 4, 4, (void *)(uintptr_t)arg1, &neverd_eh_continuation)) {
                    switch (neverd_eh_continuation) {
                    }
                    __builtin_trap(); /* a continuation the tables do not give */
                }
            }
            /* C++ try region [0x14000115C, 0x140001168): its calls pass their states to neverd_eh_msvc_invoke */
            {
                {
                    struct sub_140001128_eh_call_2 neverd_eh_call = {.a0 = __builtin_bit_cast(int64_t, v3_0 - 0x28)};
                    uintptr_t neverd_eh_continuation;
                    if (neverd_eh_msvc_invoke(sub_140001128_eh_call_2, &neverd_eh_call, &sub_140001128_eh, 5, 4, (void *)(uintptr_t)arg1, &neverd_eh_continuation)) {
                        switch (neverd_eh_continuation) {
                        case 0x140001144: goto L_140001144;
                        }
                        __builtin_trap(); /* a continuation the tables do not give */
                    }
                }
            }
        }
    }
}

/* neverd.entry: 0x14000116C */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=none
 * code=[0x14000116C, 0x140001180), unwind=0x140003C00
 * highir.structured_regions=0, fallback_regions=0
 */
void sub_14000116C(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_14000116C {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint64_t v3_0;

    v3_0 = (uint64_t)arg1 - 0x20;
    stack_storage.var_m10 = v3_0;
    sub_140001350(v3_0 - 4, arg1);
    return;
}

/* neverd.entry: 0x140001180 */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x140001180, 0x14000119C), unwind=0x140003C08
 * highir.structured_regions=0, fallback_regions=4
 * cxx.format=fh3, states=8, try_blocks=3, ip_states=8
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x14000116C
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=2, kind=direct, action=0x140001114
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=4, kind=none
 * cxx.unwind[6]: to_state=4, kind=none
 * cxx.unwind[7]: to_state=-1, kind=none
 * cxx.try[0]: states=2..3, catch_high=6, handlers=1
 *   catch[0]: type=0x140004000, handler=0x140001128, adjectives=0x8, object_offset=-56, parent_frame_offset=0
 * cxx.try[1]: states=5..5, catch_high=6, handlers=1
 *   catch[0]: type=0x140004030, handler=0x14000119C, adjectives=0x8, object_offset=-80, parent_frame_offset=0
 * cxx.try[2]: states=0..6, catch_high=7, handlers=1
 *   catch[0]: type=0x0, handler=0x140001180, adjectives=0x40, object_offset=0, parent_frame_offset=0
 * cxx.ip_state[0]: ip=0x1400010A8, state=-1
 * cxx.ip_state[1]: ip=0x1400010E8, state=3
 * cxx.ip_state[2]: ip=0x1400010F4, state=-1
 * cxx.ip_state[3]: ip=0x140001128, state=4
 * cxx.ip_state[4]: ip=0x14000115C, state=5
 * cxx.ip_state[5]: ip=0x140001168, state=4
 * cxx.ip_state[6]: ip=0x140001180, state=7
 * cxx.ip_state[7]: ip=0x14000119C, state=6
 */
uint64_t sub_140001180(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_140001180 {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint64_t v3_0;

    v3_0 = (uint64_t)arg1 - 0x20;
    stack_storage.var_m10 = v3_0;
    *(uint32_t *)(v3_0 - 0x34) = 0xFFFFFED4;
    return 0x140001104;
}

/* neverd.entry: 0x14000119C */
/* neverd.exception: encoding=arm64-unpacked, status=complete, personality=__CxxFrameHandler3
 * code=[0x14000119C, 0x1400011C8), unwind=0x140003C18
 * highir.structured_regions=2, fallback_regions=2
 * cxx.format=fh3, states=8, try_blocks=3, ip_states=8
 * cxx.unwind[0]: to_state=-1, kind=none
 * cxx.unwind[1]: to_state=0, kind=direct, action=0x14000116C
 * cxx.unwind[2]: to_state=1, kind=none
 * cxx.unwind[3]: to_state=2, kind=direct, action=0x140001114
 * cxx.unwind[4]: to_state=1, kind=none
 * cxx.unwind[5]: to_state=4, kind=none
 * cxx.unwind[6]: to_state=4, kind=none
 * cxx.unwind[7]: to_state=-1, kind=none
 * cxx.try[0]: states=2..3, catch_high=6, handlers=1
 *   catch[0]: type=0x140004000, handler=0x140001128, adjectives=0x8, object_offset=-56, parent_frame_offset=0
 * cxx.try[1]: states=5..5, catch_high=6, handlers=1
 *   catch[0]: type=0x140004030, handler=0x14000119C, adjectives=0x8, object_offset=-80, parent_frame_offset=0
 * cxx.try[2]: states=0..6, catch_high=7, handlers=1
 *   catch[0]: type=0x0, handler=0x140001180, adjectives=0x40, object_offset=0, parent_frame_offset=0
 * cxx.ip_state[0]: ip=0x1400010A8, state=-1
 * cxx.ip_state[1]: ip=0x1400010E8, state=3
 * cxx.ip_state[2]: ip=0x1400010F4, state=-1
 * cxx.ip_state[3]: ip=0x140001128, state=4
 * cxx.ip_state[4]: ip=0x14000115C, state=5
 * cxx.ip_state[5]: ip=0x140001168, state=4
 * cxx.ip_state[6]: ip=0x140001180, state=7
 * cxx.ip_state[7]: ip=0x14000119C, state=6
 */
uint64_t sub_14000119C(int64_t arg0, int64_t arg1) {
    _Alignas(16) struct frame_14000119C {
        uint64_t var_m10;
        uint8_t gap8[24];
    } stack_storage;
    uint32_t t12_1;
    uint32_t t12_2;
    uint64_t v3_0;

    /* C++ try region [0x14000119C, 0x1400011C8): its calls pass their states to neverd_eh_msvc_invoke */
    {
        /* C++ try region [0x14000119C, 0x1400011C8): its calls pass their states to neverd_eh_msvc_invoke */
        {
            v3_0 = (uint64_t)arg1 - 0x20;
            stack_storage.var_m10 = v3_0;
            t12_1 = *(uint32_t *)((uintptr_t)(*(uint64_t *)(v3_0 - 0x30)) + 8);
            t12_2 = *(uint32_t *)(*(int64_t *)(v3_0 - 0x18));
            *(int32_t *)(v3_0 - 0x34) = t12_2 + t12_1;
            return 0x140001144;
        }
    }
}

/* neverd.entry: 0x140001384 */
/* neverd.exception: encoding=arm64-packed, status=complete, personality=none
 * code=[0x140001384, 0x1400013A0)
 * highir.structured_regions=0, fallback_regions=0
 */
void sub_140001384(void* arg0, void* arg1) {
    sub_1400013A0((void*)(uintptr_t)(arg0), (void*)(uintptr_t)(arg1));
    *(uint64_t *)arg0 = (uintptr_t)&g_140003000_bytes.b[8];
    return;
}

/* neverd.entry: 0x1400013A0 */
void sub_1400013A0(void* arg0, void* arg1) {
    *(uint64_t *)arg0 = (uintptr_t)&g_140003000_bytes.b[176];
    *(int32_t *)(arg0 + 8) = *(int32_t *)(arg1 + 8);
    return;
}

/* neverd.entry: 0x1400013B8 */
void sub_1400013B8(void) {
    return;
}
/* neverd.support: neverd_eh_msvc.c neverd_eh_msvc.h neverd_eh_msvc_aarch64.S (NeverD's C support library, resources/c-support: build neverd_eh_msvc.c, neverd_eh_msvc_aarch64.S and this C with clang for ARM64 Windows, and link with the Microsoft C++ runtime) */
