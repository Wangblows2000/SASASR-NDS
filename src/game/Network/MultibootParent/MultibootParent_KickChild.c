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
} UnkStruct_0204097c;

BOOL MB_CommResponseRequest(u32, int);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32);
void MB_DisconnectChild(u32);

void MultibootParent_KickChild(UnkStruct_0204097c *p, u32 ch) {
    u32 e;
    if (MB_CommResponseRequest(ch, 0) == 0) {
        u16 m = ~(1 << ch);
        e = OS_DisableInterrupts();
        p->f2 &= m;
        p->f4 &= m;
        p->f6 &= m;
        p->f8 &= m;
        p->fa &= m;
        p->fc &= m;
        OS_RestoreInterrupts(e);
        MB_DisconnectChild(ch);
    } else {
        e = OS_DisableInterrupts();
        p->f4 &= (u16)~(1 << ch);
        p->f2 &= (u16)~(1 << ch);
        OS_RestoreInterrupts(e);
    }
}

#pragma thumb reset
