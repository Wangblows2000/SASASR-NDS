#include <nitro/types.h>

#pragma thumb on

void MIi_CpuClear16(u32 v, void *dst, u32 size);
void MIi_CpuClearFast(u32 v, void *dst, u32 size);
void MIi_CpuCopy16(const void *src, void *dst, u32 size);
BOOL MBi_ReadIconFile(const void *name, u8 *dst, BOOL big);
s32 MBi_GetStringLength(const u16 *s);

typedef struct {
    u32 pad0;
    const u16 *name;
    const void *text;
    const void *icon;
    const void *pal;
    u32 ggid;
    u8 nplayers;
} UnkStruct_020d29fc;

void MB_MakeGameInfo(u8 *work, UnkStruct_020d29fc *p, const void *user) {
    BOOL e1;
    BOOL e2;
    MIi_CpuClear16(0, work, 0x4c0);
    work[0x4b2] = 0;
    e1 = TRUE;
    if (MBi_ReadIconFile(p->icon, work, TRUE)) {
        e1 = FALSE;
    }
    e2 = FALSE;
    if (!MBi_ReadIconFile(p->pal, work, FALSE)) {
        e2 = TRUE;
    }
    if ((e1 | e2) != 0) {
        work[0x4b2] = 1;
        MIi_CpuClearFast(0, work, 0x220);
    }
    *(u32 *)(work + 0x4b8) = p->ggid;
    if (user != NULL) {
        MIi_CpuCopy16(user, work + 0x220, 0x16);
    }
    work[0x236] = p->nplayers;
    {
        u32 n = MBi_GetStringLength(p->name) * 2;
        MIi_CpuCopy16(p->name, work + 0x238, (u16)n);
    }
    MIi_CpuCopy16(p->text, work + 0x298, 0xc0);
    work[0x358] = 1;
    *(u16 *)(work + 0x35a) = 1;
    *(u16 *)(work + 0x4b0) = 1;
}

#pragma thumb reset
