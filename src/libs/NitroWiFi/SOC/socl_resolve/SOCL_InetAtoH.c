/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 CPSDnsIp[];
s32 CPS_Resolve();
s32 OS_RestoreInterrupts();

s32 SOCL_InetAtoH(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)CPSDnsIp;
    s32 t2 = *(u32 *)((u8 *)CPSDnsIp + 0x4);
    *(u32 *)CPSDnsIp = 0;
    *(u32 *)((u8 *)CPSDnsIp + 0x4) = 0;
    s32 t3 = CPS_Resolve(p0, 0);
    *(u32 *)CPSDnsIp = t1;
    *(u32 *)((u8 *)CPSDnsIp + 0x4) = t2;
    OS_RestoreInterrupts(t0);
    return t3;
}

#pragma thumb reset
