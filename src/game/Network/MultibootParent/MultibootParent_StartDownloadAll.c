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
} UnkStruct_020409f0;

s32 MultibootParent_GetChildState(UnkStruct_020409f0 *, u32);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32);
void MB_DisconnectChild(u32);

void MultibootParent_StartDownloadAll(UnkStruct_020409f0 *p) {
    u16 ch;
    p->f0 = 3;
    for (ch = 1; ch < 16; ch++) {
        u32 bit = 1 << ch;
        if ((p->f2 & bit) && MultibootParent_GetChildState(p, ch) == 1) {
            u16 m = ~bit;
            u32 e = OS_DisableInterrupts();
            p->f2 &= m;
            p->f4 &= m;
            p->f6 &= m;
            p->f8 &= m;
            p->fa &= m;
            p->fc &= m;
            OS_RestoreInterrupts(e);
            MB_DisconnectChild(ch);
        }
    }
}

#pragma thumb reset
