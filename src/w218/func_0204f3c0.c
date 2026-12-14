#include <nitro/types.h>

typedef struct { u16 v[3]; } U16x3;
typedef struct { u32 v[3]; } U32x3;
extern const U16x3 data_020ed97c;
extern const U16x3 data_020ed984;
extern const U32x3 data_020ed98c;

#pragma thumb on
u32 func_0204f3c0(const u8 *src, u16 *dst, u32 n)
{
    U16x3 keys = data_020ed97c;
    U16x3 out = data_020ed984;
    U32x3 skip = data_020ed98c;
    u32 i;
    u32 j = 0;
    u16 code;
    u32 k;
    for (i = 0; i < n; i++, j++) {
        dst[j] = src[i];
        if (dst[j] == 0)
            break;
        code = (u16)((src[i] << 8) + src[i + 1]);
        for (k = 0; k < 3; k++) {
            if (code == keys.v[k]) {
                dst[j] = out.v[k];
                i += skip.v[k];
                break;
            }
        }
    }
    dst += n;
    *dst = 0;
    return i;
}
#pragma thumb reset
