#include <nitro/types.h>

#pragma thumb on

typedef struct UnkBuf_02055460 {
    u8 pad0[4];
    u32 cap;       /* 0x04 */
    char *str;     /* 0x08 */
} UnkBuf_02055460;

typedef struct UnkArg_02055460 {
    u8 pad0[0xc];
    void **val;    /* 0x0c */
} UnkArg_02055460;

extern char data_02109064[];
u32 func_020e378c(const char *s);
void func_020d680c(char *dst, const char *fmt, ...);

void func_02055460(s32 p0, UnkArg_02055460 *p1) {
    UnkBuf_02055460 *b;
    char *s;
    s = (char *)p1->val[1];
    b = (UnkBuf_02055460 *)p1->val[0];
    if (func_020e378c(s) < b->cap) {
        func_020d680c(b->str, data_02109064, s);
    }
}

#pragma thumb reset
