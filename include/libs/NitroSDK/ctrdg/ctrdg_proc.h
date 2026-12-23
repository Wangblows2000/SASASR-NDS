#ifndef LIBS_NITROSDK_CTRDG_CTRDG_PROC_H
#define LIBS_NITROSDK_CTRDG_CTRDG_PROC_H

#include <nitro/types.h>
#include "base.h"

typedef struct CTRDGProcWork CTRDGProcWork;

struct CTRDGProcWork {
    /* 000 */ BOOL isModuleInfoInitialized;  /* set by CTRDGi_InitModuleInfo */
    /* 004 */ BOOL isPhiChanging;  /* cleared by CTRDGi_CallbackForSetPhi; no other user in the ROM */
    /* 008 */ BOOL isInitialized;  /* CTRDG_Init */
    /* 00c */ BOOL isPulledOutHandled;
    /* 010 */ u32 unk_10;  /* no user */
    /* 014 */ u32 unk_14;  /* no user */
    /* 018 */ BOOL (*pulledOutCallback)(void);  /* TRUE = terminate */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sWork_ctrdg_proc[];
extern u8 sHeaderBuf_ctrdg_proc[];
extern u8 data_0212c2c4[];
extern u8 sTaskThread_ctrdg_proc[];

void CTRDG_Init(void);
void CTRDGi_InitModuleInfo(void);
void CTRDGi_CallbackForInitModuleInfo(s32 p0, s32 p1);
void CTRDGi_PulledOutCallback(u32 tag, u32 data, BOOL err);
void CTRDG_SetPulledOutCallback(s32 p0);
void CTRDG_TerminateForPulledOut(void);
void CTRDG_SendToARM7(s32 p0);
void CTRDGi_CallbackForSetPhi(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CTRDG_CTRDG_PROC_H */
