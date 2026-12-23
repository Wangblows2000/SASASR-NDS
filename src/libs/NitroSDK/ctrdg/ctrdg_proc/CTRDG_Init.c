#include <nitro/types.h>

typedef struct {
    u8 _0[8];
    u32 initialized;  /* 0x08 */
    u32 fc;           /* 0x0c */
    u8 _10[8];
    u32 f18;          /* 0x18 */
} UnkState_020e0160;

extern UnkState_020e0160 sWork_ctrdg_proc;
extern u8 sTaskThread_ctrdg_proc[];

void CTRDGi_InitCommon(void);
void PXI_Init(void);
BOOL PXI_IsCallbackReady(u32 tag, u32 flag);
void PXI_SetFifoRecvCallback(u32 tag, void *cb);
void CTRDGi_InitModuleInfo(void);
void CTRDGi_InitTaskThread(void *p);
void CTRDG_Enable(u32 enable);
void CTRDGi_CallbackForInitModuleInfo(void);
void CTRDGi_PulledOutCallback(void);
void CTRDGi_CallbackForSetPhi(void);

#pragma thumb on
void CTRDG_Init(void) {
    if (sWork_ctrdg_proc.initialized) {
        return;
    }
    sWork_ctrdg_proc.initialized = 1;
    CTRDGi_InitCommon();
    sWork_ctrdg_proc.fc = 0;
    PXI_Init();
    while (!PXI_IsCallbackReady(0xd, 1)) {
    }
    PXI_SetFifoRecvCallback(0xd, CTRDGi_CallbackForInitModuleInfo);
    CTRDGi_InitModuleInfo();
    PXI_SetFifoRecvCallback(0xd, NULL);
    PXI_SetFifoRecvCallback(0xd, CTRDGi_PulledOutCallback);
    sWork_ctrdg_proc.f18 = 0;
    CTRDGi_InitTaskThread(sTaskThread_ctrdg_proc);
    PXI_SetFifoRecvCallback(0x11, CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(0);
}
#pragma thumb reset
