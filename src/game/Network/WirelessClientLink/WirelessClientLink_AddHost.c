#include <nitro/types.h>
#include <w55/wlchild.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    u8 mac[6];
    u8 pada[0x44 - 0xa];
    u32 f44;
    u16 f48;
} UnkInfo_02046c30;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MIi_CpuCopyFast(const void *src, void *dst, u32 n);

static inline BOOL MacEq(const u8 *a, const u8 *b) {
    if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2] && a[3] == b[3] && a[4] == b[4] && a[5] == b[5]) {
        return TRUE;
    }
    return FALSE;
}

void WirelessClientLink_AddHost(UnkStruct_wlchild *p, UnkInfo_02046c30 *info, u32 a) {
    u32 i;
    if (info->f44 == 0x008002d2) {
        u32 n = p->f3ef0;
        for (i = 0; i < 16; i++) {
            if (i == n || MacEq(&p->ptrs[i]->f8[4], info->mac)) {
                BOOL isNew = (i == n) ? TRUE : FALSE;
                UnkStruct_wlbss *e = p->ptrs[i];
                u32 en = OS_DisableInterrupts();
                if (isNew || *(u16 *)&e->f8[0x48] != info->f48) {
                    e->f4 = ++p->f3f00;
                }
                e->f0 = a;
                MIi_CpuCopyFast(info, e->f8, 0xc0);
                p->f322c = 1;
                if (isNew) {
                    p->f3ef0++;
                }
                OS_RestoreInterrupts(en);
                return;
            }
        }
    }
}

#pragma thumb reset
