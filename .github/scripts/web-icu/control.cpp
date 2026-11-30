#include <unicode/uchar.h>
#include <unicode/unorm2.h>
#include <unicode/ustring.h>
#include <unicode/uversion.h>
#include <cstdio>

int main() {
  UVersionInfo provider{}, unicode{};
  u_getVersion(provider);
  u_getUnicodeVersion(unicode);
  UErrorCode status = U_ZERO_ERROR;
  const UNormalizer2 *nfc = unorm2_getNFCInstance(&status);
  const UChar decomposed[] = {0x65, 0x301}, sharp[] = {0xdf};
  UChar composed[4] = {}, folded[4] = {};
  const auto nc = unorm2_normalize(nfc, decomposed, 2, composed, 4, &status);
  const auto nf = u_strFoldCase(folded, 4, sharp, 1, U_FOLD_CASE_DEFAULT, &status);
  std::printf("%d.%d %d.%d %d %d %04x %04x %04x\n", provider[0], provider[1],
              unicode[0], unicode[1], nc, nf, composed[0], folded[0], folded[1]);
  return U_FAILURE(status) || nc != 1 || nf != 2 || composed[0] != 0xe9 ||
         folded[0] != 0x73 || folded[1] != 0x73 || provider[0] != 77 ||
         provider[1] != 1 || unicode[0] != 16 || unicode[1] != 0;
}
