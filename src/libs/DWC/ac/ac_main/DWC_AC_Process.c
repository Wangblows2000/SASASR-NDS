#include <nitro/types.h>

#pragma thumb on

u32 DWCi_AC_GetState(void);
s32 DWCi_AC_unk_0206f3d0(void);
s32 DWCi_AC_unk_0206f3d4(void);
s32 DWCi_AC_ProcessStartup(void);
void DWCi_AC_SetError(s32 st);
s32 DWCi_AC_ProcessError(void);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 x);
u32 DWCi_AC_ProcessSearch(void);
void DWCi_AC_SetState(s32 st);
s32 DWCi_AC_ProcessConnect(void);
s32 DWCi_AC_ProcessDisconnect(void);
s32 DWCi_AC_ProcessNetwork(void);
s32 DWCi_AC_CheckDuplicateAp(void);
void DWCi_AC_FreeWorkMemory(void);

s32 DWC_AC_Process(void) {
    u32 st = DWCi_AC_GetState();
    if (st == 1) {
        if (DWCi_AC_unk_0206f3d0() != 0) {
            if (DWCi_AC_unk_0206f3d4() != 0) {
                st = DWCi_AC_ProcessStartup();
            } else {
                DWCi_AC_SetError(8);
                st = DWCi_AC_ProcessError();
            }
        } else {
            DWCi_AC_SetError(7);
            st = DWCi_AC_ProcessError();
        }
    } else if (st < 7) {
        u32 irq = OS_DisableInterrupts();
        st = DWCi_AC_ProcessSearch();
        DWCi_AC_SetState(st);
        OS_RestoreInterrupts(irq);
    } else if (st < 9) {
        st = DWCi_AC_ProcessConnect();
    } else if (st < 10) {
        st = DWCi_AC_ProcessDisconnect();
    } else if (st < 0x10) {
        st = DWCi_AC_ProcessNetwork();
    } else if (st == 0x11) {
        st = DWCi_AC_ProcessError();
    }
    DWCi_AC_SetState(st);
    if (st == 0x10) {
        s32 r = DWCi_AC_CheckDuplicateAp();
        DWCi_AC_FreeWorkMemory();
        return r;
    }
    if (st == 0x12) {
        DWCi_AC_FreeWorkMemory();
        return -1;
    }
    return 0;
}

#pragma thumb reset
