#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 addr[6];
    u16 f6;
} UnkStruct_020769fc;

void AOSS_MemCpy(void *dst, const void *src, u32 n);
u16 AOSS_Rand(void);
u16 AOSS_HToNs(u16 v);

void AOSS_MakePacketIds(s32 n, UnkStruct_020769fc *e, const void *src) {
    s32 i;
    for (i = 0; i < n; i++) {
        AOSS_MemCpy(e->addr, src, 6);
        e->f6 = AOSS_Rand();
        e->f6 = AOSS_HToNs(*(volatile u16 *)&e->f6);
        e++;
    }
}

#pragma thumb reset
