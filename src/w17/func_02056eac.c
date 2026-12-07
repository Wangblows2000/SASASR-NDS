#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    void *f8;
    u8 padc[4];
    u8 f10;
    u8 pad11[0xf];
    s32 f20;
    u8 pad24[4];
    s32 f28;
} UnkStruct_02056eac;

void *func_020567ac(s32 size, s32 a, s32 b);
void func_020cb280(void *p);
BOOL func_020cb61c(void *p, void *q);
s32 func_020cb628(void *p);

#pragma thumb on
s32 func_02056eac(UnkStruct_02056eac *o, void *src, s32 mode) {
    void *buf;
    if (src != NULL) {
        switch (mode) {
        case 1:
        case 2:
            break;
        case 4:
            return 1;
        }
        buf = func_020567ac(0x48, 1, 0);
        if (buf == NULL) {
            return 1;
        }
        func_020cb280(buf);
        if (!func_020cb61c(buf, src)) {
            return 1;
        }
        o->f10 = 0;
        o->f20 = 0;
        if (o->f28 == 0) {
            o->f28 = func_020cb628(buf);
        }
        o->f8 = buf;
        return 0;
    }
    o->f8 = NULL;
    return 1;
}
#pragma thumb reset
