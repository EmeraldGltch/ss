#ifndef RVL_SDK_OS_UTF_H
#define RVL_SDK_OS_UTF_H

#include "common.h"
#include "stddef.h"

#ifdef __cplusplus
extern "C" {
#endif

char *OSUTF8to32(const char *utf8, u32 *utf32);
char *OSUTF32to8(u32 utf32, char *utf8);
u16 *OSUTF16to32(const u16 *utf16, u32 *utf32);
u16 *OSUTF32to16(u32 utf32, u16 *utf16);
u8 OSUTF32toANSI(u32 utf32);
u16 OSUTF32toSJIS(u32 utf32);

#ifdef __cplusplus
}
#endif
#endif
