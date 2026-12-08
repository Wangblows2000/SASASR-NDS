#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s16 type;
    s16 flag;
    u32 arg;
    s32 code;
} UnkStruct_0206e780;

u8 *func_0206f1cc(s32 mask);
void func_0206e1dc(u32 arg);

void func_0206e780(UnkStruct_0206e780 *ev) {
    u8 *o = func_0206f1cc(0x10);
    if (ev->type == 5) {
        if (ev->flag != 0) {
            switch (ev->code) {
            case 0xd:
                o[0xd14] = 1;
                return;
            case 0xf:
                o[0xd14] = 2;
                return;
            case 0x11:
                o[0xd14] = 3;
                return;
            default:
                o[0xd14] = 4;
                return;
            }
        }
    } else if (ev->type == 7) {
        func_0206e1dc(ev->arg);
    }
}

#pragma thumb reset
