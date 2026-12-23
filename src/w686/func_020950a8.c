#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkHandle_020950a8;

extern char data_0210ed30[];
extern char data_0210ed38[];
extern char data_0210ed40[];

s32 func_020d683c(char *dst, u32 size, const char *fmt, ...);
s32 func_020e378c(const char *s);
void func_020d5208(const void *src, void *dst, u32 size);
void func_020a384c(s32 a, u32 b, char *buf);

void func_020950a8(s32 a, u8 type, u32 c, const char *str) {
    char buf[0x200];
    char *p;
    s32 n = func_020d683c(buf, 0x200, data_0210ed30, data_0210ed38, 0x5a, data_0210ed40);
    buf[n] = type;
    p = &(buf + 1)[n]; /* base first: buf[n + 1] adds n before the base */
    *p = 0;
    if (str != NULL) {
        s32 len = func_020e378c(str);
        func_020d5208(str, p, len);
        p[len] = 0;
    }
    func_020a384c(a, c, buf);
}

#pragma thumb reset
