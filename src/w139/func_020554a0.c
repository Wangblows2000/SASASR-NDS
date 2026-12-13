#include <nitro/types.h>

typedef struct { u8 pad0[8]; char *buf; } UnkStr_020554a0;
typedef struct {
    u8 pad0[0xc];
    char **args; /* 0x0c */
} UnkArg_020554a0;

u32 func_020e378c(const char *s);

#pragma thumb on

void func_020554a0(s32 p0, UnkArg_020554a0 *p1) {
    UnkStr_020554a0 *dst = (UnkStr_020554a0 *)p1->args[0];
    const char *fmt = p1->args[1];
    s32 k = 0;
    s32 len = func_020e378c(fmt);
    s32 i;
    for (i = 0; i < len; i++) {
        if (len - i - 3 >= 0 && fmt[i] == '{' && fmt[i + 1] >= '0' && fmt[i + 1] <= '9' && fmt[i + 2] == '}') {
            s32 n = fmt[i + 1] - '0';
            u32 j;
            char **a;
            i += 2;
            for (j = 0; j < func_020e378c((a = p1->args)[n + 2]); j++) {
                dst->buf[k++] = a[n + 2][j];
            }
        } else {
            dst->buf[k++] = fmt[i];
        }
    }
    dst->buf[k] = 0;
}

#pragma thumb reset
