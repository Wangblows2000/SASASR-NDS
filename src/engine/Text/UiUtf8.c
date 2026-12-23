// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Text/UiUtf8.h"

#pragma thumb on
/* UTF-8 -> UTF-16; the trailing `*d |= *s++ & 0x3f` is tail-merged across branches */
extern "C" void Text_Utf8ToUtf16(volatile u16 *d, const s8 *s) {
    while (*s != 0) {
        if (!(*s & 0x80)) {
            *d = *s++;
        } else if ((*s & 0xe0) == 0xc0) {
            *d = (*s++ & 0x1f) << 6;
            *d |= (u16)(*s++ & 0x3f);
        } else {
            *d = (*s++ & 0xf) << 12;
            *d |= (u16)((*s++ & 0x3f) << 6);
            *d |= (u16)(*s++ & 0x3f);
        }
        d++;
    }
    *d = 0;
}
#pragma thumb reset
