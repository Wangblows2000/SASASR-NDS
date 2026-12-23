#ifndef LIBS_DWC_UTIL_MOV_MBP_H
#define LIBS_DWC_UTIL_MOV_MBP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/mb/types.h"

typedef struct MBPChildInfo MBPChildInfo;
typedef struct MBUserInfo MBUserInfo;
typedef struct UnkArg_0208a9c0 UnkArg_0208a9c0;
typedef struct UnkMac_0208a9c0 UnkMac_0208a9c0;
typedef struct UnkStruct_0212037c_DWCi_MOV_MBP_Init UnkStruct_0212037c_DWCi_MOV_MBP_Init;

struct MBPChildInfo {
    /* 000 */ MBUserInfo user;
    /* 016 */ u8 macAddress[6];
    /* 01c */ u16 playerNo;  /* 0x1c = aid */
};

struct UnkStruct_0212037c_DWCi_MOV_MBP_Init {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
};

struct UnkMac_0208a9c0 {
    u8 b[6];
};

struct UnkArg_0208a9c0 {
    u16 f0;
    u8 pad2[8];
    UnkMac_0208a9c0 mac;  /* 0x0a */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u16 *sBitmapTable_mov_mbp[6];
extern UnkStruct_0212037c_DWCi_MOV_MBP_Init *sWork_mov_mbp;

void DWCi_MOV_MBP_SetWork(s32 p0);
void DWCi_MOV_MBP_Init(s32 a, s32 b);
void DWCi_MOV_MBP_Start(s32 p0, s32 p1);
BOOL DWCi_MOV_MBP_RegistFile(u32 *p);
void DWCi_MOV_MBP_AcceptChild(u16 aid);
void DWCi_MOV_MBP_KickChild(u16 aid);
void DWCi_MOV_MBP_StartDownload(u16 aid);
void DWCi_MOV_MBP_StartDownloadAll(void);
BOOL DWCi_MOV_MBP_IsBootableAll(void);
void DWCi_MOV_MBP_StartRebootAll(void);
void DWCi_MOV_MBP_Cancel(void);
void DWCi_MOV_MBP_CheckAllReboot(void);
void DWCi_MOV_MBP_ParentStateCallback(u16 aid, s32 ev, UnkArg_0208a9c0 *arg);
void DWCi_MOV_MBP_ChangeState(s32 p0);
s32 DWCi_MOV_MBP_GetState(void);
u16 DWCi_MOV_MBP_GetChildBmp(s32 idx);
int DWCi_MOV_MBP_GetChildState(int aid);
void *DWCi_MOV_MBP_GetChildInfo(int aid);
u16 DWCi_MOV_MBP_GetPlayerNo(const u8 *mac);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_MOV_MBP_H */
