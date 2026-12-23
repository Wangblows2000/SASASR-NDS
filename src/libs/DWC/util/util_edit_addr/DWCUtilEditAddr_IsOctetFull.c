#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8];
    u8 ent[4][3];   /* 0x08 */
    u8 f14;         /* 0x14 */
} UnkObj_02120304;

extern UnkObj_02120304 *sWork_util_edit_addr;
void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 atoi(const u8 *s);

BOOL DWCUtilEditAddr_IsOctetFull(s32 n) {
    u8 *e = sWork_util_edit_addr->ent[sWork_util_edit_addr->f14];
    u8 buf[4];
    s32 i;
    if (e[0] != 0 && e[0] != 0x20) {
        return TRUE;
    }
    MI_CpuCopy8(e, buf, 3);
    buf[3] = 0;
    for (i = 0; i < 3; i++) {
        if (buf[i] != 0) {
            break;
        }
        buf[i] = 0x20;
    }
    if (atoi(buf) >= n) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
