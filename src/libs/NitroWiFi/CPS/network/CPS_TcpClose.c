#include <nitro/types.h>
#include <w41/ip.h>
#include <w41/sock.h>

#pragma thumb on

typedef struct { u8 pad[4]; W41Sock *cur; } UnkStruct_02129724;
extern UnkStruct_02129724 OSi_ThreadInfo;
void CPSi_SslClose(W41Pcb *c);
u64 OS_GetTick(void);
void OS_YieldThread__(void);

void CPS_TcpClose(void) {
    W41Pcb *c = OSi_ThreadInfo.cur->pcb;
    u32 t;
    if (c == 0) return;
    if (c->pad9 != 0) CPSi_SslClose(c);
    t = (u32)(OS_GetTick() >> 16);
    while (wfailed.poll() != 0 && c->type != 0 && (s32)((u32)(OS_GetTick() >> 16) - t) < 0x27) {
        OS_YieldThread__();
    }
    c->type = 0;
}

#pragma thumb reset
