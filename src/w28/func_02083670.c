#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8];
    u8 ent[4][3];   /* 0x08 */
    u8 f14;         /* 0x14 */
} UnkObj_02120304;

extern UnkObj_02120304 *data_02120304;
void func_020d5208(const void *src, void *dst, u32 n);
s32 func_020e49ac(const u8 *s);

BOOL func_02083670(s32 n) {
    u8 *e = data_02120304->ent[data_02120304->f14];
    u8 buf[4];
    s32 i;
    if (e[0] != 0 && e[0] != 0x20) {
        return TRUE;
    }
    func_020d5208(e, buf, 3);
    buf[3] = 0;
    for (i = 0; i < 3; i++) {
        if (buf[i] != 0) {
            break;
        }
        buf[i] = 0x20;
    }
    if (func_020e49ac(buf) >= n) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
