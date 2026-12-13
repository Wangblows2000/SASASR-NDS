#include <nitro/types.h>

typedef struct {
    u8 pad0[0x174];
    u8 f174[0xb08 - 0x174];
    s32 fb08;
} UnkG_02008c00;

typedef struct {
    u8 pad0[0x60];
    void *f60;
} UnkH_02008c00;

typedef struct {
    u8 pad0[8];
    u32 f8;
} Obj_02008c00;

extern void *data_027e018c;
extern UnkG_02008c00 *data_027e0064;
extern UnkH_02008c00 *data_027e006c;
extern s32 data_02114998;
extern s32 data_021149ac;

BOOL func_02042f34(void *);
BOOL func_02036da0(void);
void func_020132d4(void *, s32);

#pragma thumb on

static inline void SetMode_02008c00(void)
{
    switch (data_027e0064->fb08) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        data_02114998 = 6;
        break;
    case 16:
        if (data_027e006c->f60 != NULL && func_02036da0()) {
            func_020132d4(data_027e0064->f174, 0x1f);
        }
        data_02114998 = 10;
        break;
    default:
        data_02114998 = 10;
        break;
    }
}
void func_02008c00(Obj_02008c00 *o)
{
    if (func_02042f34(data_027e018c)) {
        data_02114998 = 4;
    } else {
        SetMode_02008c00();
    }
    switch (o->f8) {
    case 0:
        data_021149ac = 0;
        break;
    case 1:
    case 2:
        data_021149ac = 1;
        break;
    case 3:
        data_021149ac = 2;
        break;
    }
}

#pragma thumb reset
