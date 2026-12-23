/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_YieldThread();
s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();
s32 tck_send_finack();
s32 tck_send_ack();

void CPSi_TcpShutdownRaw(u8 *p0) {
    OS_YieldThread();
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u8 *)((u8 *)p0 + 0x8);
    if ((u32)((u32)((*(u8 *)((u8 *)p0 + 0x8) + 0xfd) << 0x18) >> 0x18) <= (u32)1) {
        *(u8 *)((u8 *)p0 + 0x8) = 7;
        OS_RestoreInterrupts(t0, 7, t1);
        tck_send_finack(p0);
        return;
    }
    if (t1 != 0) {
        OS_RestoreInterrupts();
        tck_send_ack(p0, 2);
        return;
    }
    OS_RestoreInterrupts();
}

#pragma thumb reset
