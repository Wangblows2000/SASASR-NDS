#include <nitro/types.h>

#pragma thumb on

typedef struct UnkBuf_020554a0 {
    u8 pad0[4];
    u32 cap;       /* 0x04 */
    char *str;     /* 0x08 */
} UnkBuf_020554a0;

typedef struct UnkArg_020554a0 {
    u8 pad0[0xc];
    void **val;    /* 0x0c */
} UnkArg_020554a0;

u32 func_020e378c(const char *s);

void func_020554a0(s32 p0, UnkArg_020554a0 *p1) {
    char *src;
    s32 len;
    s32 i;
    UnkBuf_020554a0 *dst;
    s32 j;
    s32 k;
    u32 m;
    dst = (UnkBuf_020554a0 *)p1->val[0];
    src = (char *)p1->val[1];
    j = 0;
    len = func_020e378c(src);
    for (i = 0; i < len; i++) {
        if (len - i - 3 >= 0 && src[i] == '{' && (src + i)[1] >= '0' && (src + i)[1] <= '9' && (src + i)[2] == '}') {
            k = (src + i)[1] - '0';
            i += 2;
            for (m = 0; m < func_020e378c((char *)p1->val[k + 2]); m++) {
                dst->str[j++] = ((char *)p1->val[k + 2])[m];
            }
        } else {
            dst->str[j++] = src[i];
        }
    }
    dst->str[j] = 0;
}

#pragma thumb reset
