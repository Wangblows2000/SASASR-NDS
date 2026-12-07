#include <nitro/types.h>

typedef struct {
    u8 pad0[0x50];
    char *f50;
    u8 pad54[3];
    u8 f57;
    u8 pad58;
    s8 f59;
} UnkEntry_02059d0c;

extern char data_02109adc[];
extern char data_02109ae0[];
extern char data_02109ae4[];
BOOL func_0205889c(void *o);
u32 func_0205706c(const char *s);
void *func_020567ac(s32 a, s32 size, s32 b);
void func_02057084(char *dst, const char *src);
char *func_02057094(const char *s, const char *sub);
void func_0205707c(char *dst, const char *src, s32 n);
s32 func_02059db4(void *o, UnkEntry_02059d0c *e);
s32 func_02059f38(void *o, UnkEntry_02059d0c *e);

#pragma thumb on
s32 func_02059d0c(void *o, UnkEntry_02059d0c *e, const char *name) {
    if (!func_0205889c(o)) {
        return 0;
    }
    if (name != NULL) {
        e->f50 = func_020567ac(1, func_0205706c(name) + 1, 0);
        if (e->f50 != NULL) {
            func_02057084(e->f50, name);
        }
    }
    if (e->f59 == 1) {
        const char *ext;
        char *p;
        if (e->f57) {
            e->f59 = 12;
            ext = data_02109adc;
        } else {
            e->f59 = 11;
            ext = data_02109ae0;
        }
        p = func_02057094(e->f50, data_02109ae4);
        if (p != NULL) {
            func_0205707c(p + 1, ext, 3);
        }
    }
    switch (e->f59) {
    case 11:
        return func_02059db4(o, e);
    case 12:
        return func_02059f38(o, e);
    }
    return 0;
}
#pragma thumb reset
