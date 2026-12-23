#include <nitro/types.h>

typedef struct {
    u32 tag : 5;
    u32 err : 1;
    u32 data : 26;
} UnkPxiMsg;

u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);

#pragma thumb on
s32 PXI_SendWordByFifo(u32 tag, u32 data, BOOL err) {
    UnkPxiMsg m;
    u32 e;
    m.tag = tag;
    m.err = err;
    m.data = data;
    if (*(vu16 *)0x04000184 & 0x4000) {
        *(vu16 *)0x04000184 |= 0xc000;
        return -1;
    }
    e = OS_DisableInterrupts();
    if (*(vu16 *)0x04000184 & 2) {
        OS_RestoreInterrupts(e);
        return -2;
    }
    *(vu32 *)0x04000188 = *(u32 *)&m;
    OS_RestoreInterrupts(e);
    return 0;
}
#pragma thumb reset
