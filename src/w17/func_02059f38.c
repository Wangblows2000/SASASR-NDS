#include <nitro/types.h>

typedef struct {
    void *vt;
    s32 f4;
    s32 f8;
} UnkRes_02059f38;

typedef struct {
    u8 pad0[0x30];
    u32 f30;
    s32 f34;
    s32 f38;
    u8 pad3c[0xc];
    UnkRes_02059f38 *f48;
    u8 pad4c[4];
    char *f50;
    u16 f54;
    u8 f56;
    u8 pad57;
    u8 f58;
    u8 pad59;
    u8 f5a;
} UnkEntry_02059f38;

extern u8 data_02102ddc[];
extern u8 data_0210998c[];
extern u8 data_0210995c[];
u32 func_0205706c(const char *s);
void *func_020567ac(s32 size, s32 a, s32 b);
s32 func_0205603c(void *p);

static inline s32 lower_02059f38(s32 c) {
    if (c >= 0 && c < 0x80) {
        c = data_02102ddc[c];
    }
    return c;
}

#pragma thumb on
s32 func_02059f38(void *o, UnkEntry_02059f38 *e) {
    u32 i;
    UnkRes_02059f38 *r;
    for (i = 0; i < func_0205706c(e->f50); i++) {
        if (e->f50[i] == '\\') {
            e->f50[i] = '/';
        }
        e->f50[i] = lower_02059f38(e->f50[i]);
    }
    r = func_020567ac(0xc, 1, 0);
    if (r != NULL) {
        r->f4 = func_0205603c(data_0210998c);
        r->vt = data_0210995c;
        r->f8 = 0;
    }
    if (r == NULL) {
        return 1;
    }
    e->f58 = 0;
    e->f38 = 1000;
    e->f5a = 9;
    e->f30 = 0x05622000;
    e->f56 = 4;
    e->f48 = r;
    e->f34 = 0;
    e->f54 = 2;
    r->f8 = 0;
    return 0;
}
#pragma thumb reset
