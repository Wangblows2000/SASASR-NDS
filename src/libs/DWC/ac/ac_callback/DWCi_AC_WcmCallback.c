#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s16 type;
    s16 flag;
    u32 arg;
    s32 code;
} UnkStruct_0206e780;

u8 *DWCi_AC_GetMemory(s32 mask);
void DWCi_AC_OnFoundAp(u32 arg);

void DWCi_AC_WcmCallback(UnkStruct_0206e780 *ev) {
    u8 *o = DWCi_AC_GetMemory(0x10);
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
        DWCi_AC_OnFoundAp(ev->arg);
    }
}

#pragma thumb reset
