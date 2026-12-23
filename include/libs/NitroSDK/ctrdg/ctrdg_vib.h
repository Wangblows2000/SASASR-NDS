#ifndef LIBS_NITROSDK_CTRDG_CTRDG_VIB_H
#define LIBS_NITROSDK_CTRDG_CTRDG_VIB_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct CTRDGModuleInfo CTRDGModuleInfo;
typedef struct CTRDGTaskInfo CTRDGTaskInfo;
typedef struct CTRDGTaskThread CTRDGTaskThread;
typedef struct CTRDGWork CTRDGWork;
typedef struct OSThread OSThread;
typedef struct UnkState_020e03b0 UnkState_020e03b0;
typedef struct VIBPulseState VIBPulseState;

#define CTRDG_BIT_ID_RUMBLE   2        /* (own) argument of CTRDG_IsBitID in ctrdg_vib.c */
#define CTRDG_IS_ROM_CODE     0x96     /* header +b2: module id is at +be, otherwise at 0x0801fffe */

typedef enum CTRDGPxiCommand {
    CTRDG_PXI_COMMAND_INIT_MODULE_INFO = 1,
    CTRDG_PXI_COMMAND_TERMINATE = 2,
    CTRDG_PXI_COMMAND_PULLED_OUT = 17
} CTRDGPxiCommand;

struct CTRDGModuleInfo {
    /* 000 */ u16 moduleID;  /* header +be; FFFF = no cartridge. Low byte bitID (active low), high byte numberID:5, 2 bits, disableExLsiID:1 */
    /* 002 */ u8 exLsiID[3];  /* header +b5 */
    /* 005 */ u8 isAgbCartridge : 1;  /* the game code is compared only when it is set */
    /* 005 */ u8 detectPullOut : 1;  /* set once CTRDG_IsExisting finds a difference, never cleared */
    /* 005 */ u8 : 6;
    /* 006 */ u16 makerCode;  /* header +b0 */
    /* 008 */ u32 gameCode;  /* header +ac */
};

struct CTRDGTaskInfo {
    /* 000 */ u32 (*task)(struct CTRDGTaskInfo *);
    /* 004 */ u32 (*callback)(struct CTRDGTaskInfo *);  /* called with interrupts off */
    /* 008 */ u32 result;  /* return value of task */
    /* 00c */ u8 *data;  /* +c to +20 come from the public header, no user in this ROM */
    /* 010 */ u8 *adr;
    /* 014 */ u32 offset;
    /* 018 */ u32 size;
    /* 01c */ u8 *dst;
    /* 020 */ u16 sec_num;
    /* 022 */ u8 busy;  /* cleared by the thread; seen in the source as data_0212c4ec[6] */
    /* 023 */ u8 param[1];
};

struct CTRDGTaskThread {
    /* 000 */ OSThread thread;  /* size 0xc0 */
    /* 0c0 */ CTRDGTaskInfo *volatile current;  /* NULL = idle; its setter CTRDGi_SetTask is not in the ROM */
    /* 0c4 */ CTRDGTaskInfo endTask;
};

struct CTRDGWork {
    /* 000 */ vu16 subpInitialized;  /* set to 1 by the PXI answer of the ARM7 */
    /* 002 */ u16 lockID;  /* from OS_GetLockID (020d6784); read as 0212c280+6 by two sources */
};

struct VIBPulseState {
    /* 000 */ u32 pulse_num;
    /* 004 */ u32 rest_time;
    /* 008 */ u32 on_time[6];
    /* 020 */ u32 off_time[6];
    /* 038 */ u32 repeat_num;
};

struct UnkState_020e03b0 {
    u32 initialized;
    void (*cb)(void);  /* 0x04 */
    u32 f8;            /* 0x08 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkState_020e03b0 sIsInitialized_ctrdg_vib;
extern u8 sSleepCallbackInfo_ctrdg_vib[];
extern u8 sPulseEdgeContext_ctrdg_vib[];
extern u32 data_0212c48c[];
extern u32 data_0212c4a4[];

BOOL VIB_Init(void);
void VIB_StartPulse(VIBPulseState *p);
void VIB_StopPulse(void);
void VIB_IsExistPulse(void);
s32 VIBi_PulledOutCallback(void);
void VIBi_PulseEdgeUpdate(u8 *p0);
void VIBi_PreSleepCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_CTRDG_CTRDG_VIB_H */
