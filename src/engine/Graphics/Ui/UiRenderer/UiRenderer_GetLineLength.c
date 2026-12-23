#include <nitro/types.h>
s32 UiRenderer_GetLineLength(const u16 *s) {
    s32 n = 0;
    while (*s != 0 && *s != '\n') {
        n++;
        s++;
    }
    return n;
}
