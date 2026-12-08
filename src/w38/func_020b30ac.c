#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad14[0x2c];
    u32 f40;
    u32 pad44[2];
    s32 f4c;
    u8 pad50[0x7d8];
    u32 f828;
} UnkStruct_020b30ac;

extern char *data_02113140[];
extern char data_0211368c[];
s32 func_020e378c(const char *s);
s32 func_020d680c(char *dst, const char *fmt, ...);
void func_020b279c(UnkStruct_020b30ac *m, u8 key);
s32 func_020b3cac(void *p, const char *buf, u32 x, u32 y, u32 z);
void func_0209c1d4(s32 ms);
s32 func_020b3204(UnkStruct_020b30ac *m);

s32 func_020b30ac(UnkStruct_020b30ac *m, BOOL async, u32 b, const u8 *keys, s32 nkeys, u32 x, u32 y, u32 z) {
    char buf[0x100] = {0};
    s32 i;
    s32 len;
    s32 r;
    char *s;
    m->f828 = b;
    len = 0;
    m->f40 = 0;
    for (i = 0; i < nkeys; i++) {
        s = data_02113140[keys[i]];
        if (len + func_020e378c(s) + 1 >= 0x100) {
            break;
        }
        len += func_020d680c(buf + len, data_0211368c, s);
        func_020b279c(m, keys[i]);
    }
    r = func_020b3cac(&m->f4c, buf, x, y, z);
    if (r == 0 && !async) {
        while (m->f4c == 3 || (m->f10 > 0 && r == 0)) {
            func_0209c1d4(10);
            r = func_020b3204(m);
        }
    }
    return r;
}

#pragma thumb reset
