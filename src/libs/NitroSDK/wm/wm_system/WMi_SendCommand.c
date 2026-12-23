#include <nitro/types.h>

typedef struct UnkMsg_020de16c {
    u16 cmd;
    u16 pad;
    u32 args[1];
} UnkMsg_020de16c;

extern u8 sCommandQueue_wm_system[];
UnkMsg_020de16c *WmGetCommandBuffer4Arm7(void);
void DC_StoreRange(void *p, u32 size);
s32 PXI_SendWordByFifo(u32 tag, void *msg, u32 c);
void OS_SendMessage(void *q, void *msg, u32 block);

#pragma thumb on

s32 WMi_SendCommand(u16 cmd, u16 n, ...) {
    UnkMsg_020de16c *m = WmGetCommandBuffer4Arm7();
    char *ap;
    int i;
    s32 r;
    s32 ret;
    if (m == NULL) {
        return 8;
    }
    m->cmd = cmd;
    ap = (char *)(((u32)&n & ~3) + 4);
    for (i = 0; i < n; i++) {
        m->args[i] = *(u32 *)((ap += 4) - 4);
    }
    DC_StoreRange(m, 0x100);
    r = PXI_SendWordByFifo(10, m, 0);
    OS_SendMessage(sCommandQueue_wm_system, m, 1);
    ret = 8;
    if (r >= 0) {
        ret = 2;
    }
    return ret;
}

#pragma thumb reset
