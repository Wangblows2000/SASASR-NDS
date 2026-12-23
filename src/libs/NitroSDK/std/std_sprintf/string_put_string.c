#include <nitro/types.h>
#include "w189/sbuf.h"

#pragma thumb on
void string_put_string(SBuf_w189 *b, const char *s, s32 n)
{
    u32 i;
    u32 k;
    if (n > 0) {
        k = b->rem;
        if (k > n) {
            k = n;
        }
        for (i = 0; i < k; i++) {
            b->p[i] = s[i];
        }
        b->rem -= k;
        b->p += n;
    }
}
#pragma thumb reset
