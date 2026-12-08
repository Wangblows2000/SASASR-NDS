#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[4];
    s32 f10[4];
    s32 f20;
    s32 f24[4];
} UnkObj_020242f0;

extern u8 *data_027e0064;
extern u8 *data_027e006c;
extern u8 *data_027e0074[];
void func_02007af4(void *, s32, void *);
void func_0202d678(u8 *);
void func_0202d7a4(u8 *, s32);

void func_020242f0(UnkObj_020242f0 *o) {
    s32 i;
    u8 *e;

    for (i = 0; i < *(s32 *)(data_027e0064 + 0xb0c); i++) {
        o->f8 = data_027e0074[i];
        if (*(s32 *)(o->f8 + 0x834) == 0) {
            break;
        }
    }
    func_02007af4(*(void **)(data_027e006c + 0x4c), 7, NULL);
    *(s32 *)(data_027e0064 + 0xb10) = 0;
    for (i = 0; i < 4; i++) {
        o->f10[i] = 3;
        o->f24[i] = i;
    }
    data_027e0064[0xbcb] = 1;
    *(s32 *)(data_027e0064 + 0xb1c) = 0;
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        e = data_027e0074[i];
        func_0202d678(e);
        func_0202d7a4(e, o->f10[i]);
    }
    data_027e0064[0xbd5] = 0;
    o->f20 = 0;
}

#pragma thumb reset
