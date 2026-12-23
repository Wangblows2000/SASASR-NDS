#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_02040d84;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32);
void MI_CpuCopy8(const void *, void *, u32);

s32 MultibootParent_GetChildState(UnkStruct_02040d84 *p, u32 ch) {
    UnkStruct_02040d84 c;
    u32 e = OS_DisableInterrupts();
    u16 bit = 1 << ch;
    s32 ret = 1;
    if (!(p->f2 & bit)) {
        OS_RestoreInterrupts(e);
        return 0;
    }
    MI_CpuCopy8(p, &c, sizeof(c));
    OS_RestoreInterrupts(e);
    if (c.f4 & bit) {
        return 2;
    }
    if (c.f6 & bit) {
        return 3;
    }
    if (c.f8 & bit) {
        return 4;
    }
    if (c.fa & bit) {
        return 5;
    }
    if (c.fc & bit) {
        ret = 6;
    }
    return ret;
}

#pragma thumb reset
