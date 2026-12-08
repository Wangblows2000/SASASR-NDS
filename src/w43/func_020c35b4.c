#include <nitro/types.h>

#pragma thumb on

typedef struct UnkHdr_020c35b4 {
    u32 unk0;
    u16 unk4;
    u16 unk6;
} UnkHdr_020c35b4;

void func_020c3590(s32 bg, BOOL ext, const u32 *p, u32 p3);

void func_020c35b4(s32 bg, const u32 *p, const UnkHdr_020c35b4 *h, u32 p3) {
    if (h->unk6 == 0 && h->unk4 == 1) {
        BOOL ext;
        if (bg <= 3) {
            ext = (*(vu32 *)0x04000000 & 0x40000000) ? TRUE : FALSE;
        } else {
            ext = (*(vu32 *)0x04001000 & 0x40000000) ? TRUE : FALSE;
        }
        func_020c3590(bg, ext, p, p3);
    } else {
        func_020c3590(bg, (*p == 3 || h->unk6 == 1) ? FALSE : TRUE, p, p3);
    }
}

#pragma thumb reset
