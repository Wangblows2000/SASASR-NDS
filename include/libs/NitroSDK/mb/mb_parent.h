#ifndef LIBS_NITROSDK_MB_MB_PARENT_H
#define LIBS_NITROSDK_MB_MB_PARENT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/mb/types.h"

typedef struct MBCommChildBlockHeader MBCommChildBlockHeader;
typedef struct MBCommRequestData MBCommRequestData;
typedef struct MBUserInfo MBUserInfo;
typedef struct MBiCacheInfo MBiCacheInfo;
typedef struct MBiCacheList MBiCacheList;
typedef struct MBiTaskInfo MBiTaskInfo;
typedef struct UnkArg_020d1418 UnkArg_020d1418;
typedef struct UnkWm_020d1e10 UnkWm_020d1e10;

struct MBCommChildBlockHeader {
    /* 000 */ u8 type;
    /* 001 */ u8 pad_1;
    /* 002 */ union { struct { u8 piece; u8 data[0x11]; } fileRequest; struct { u16 blockNo; u8 data[0x10]; } next; } u;
};

struct MBCommRequestData {
    /* 000 */ u32 ggid;
    /* 004 */ MBUserInfo user;
    /* 01a */ u16 version;
    /* 01c */ u8 fileId;
};

struct MBiCacheInfo {
    /* 000 */ u32 src;  /* ROM address */
    /* 004 */ u32 len;
    /* 008 */ u8 *ptr;
    /* 00c */ u32 state;
};

struct MBiCacheList {
    /* 000 */ u32 lifetime;  /* misses to wait before a slot is replaced; 2 after a reload, 0 after a hit */
    /* 004 */ u8 unk_4[0xc];
    /* 010 */ char archiveName [4];  /* "rom" */
    /* 014 */ u32 archiveNameLength;
    /* 018 */ void *archive;  /* used when the name is not found */
    /* 01c */ u8 unk_1c[0x14];
    /* 030 */ MBiCacheInfo slots[4];  /* slot 0 ROM header, slot 1 start of the ARM9 code (ptr +48); slot 3 in use (+6c) = code held in pieces */
};

struct UnkArg_020d1418 {
    u16 apiid;   /* 0x00 */
    u16 err;     /* 0x02 */
    u8 pad4[0xc];
    u16 aid;     /* 0x10 */
};

struct UnkWm_020d1e10 {
    u8 pad0[0x14e4];
    u32 state[16];  /* 0x14e4 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sLastSentFileInfo_mb_parent;
extern u32 sNextBlockFlags_mb_parent;
extern UnkWm_020d1e10 *gMBParentWork;

void MB_CommSetParentStateCallback(s32 p0);
void *MB_CommGetChildUser(u32 idx);
s32 MB_CommIsBootable(s32 p0);
BOOL MB_CommResponseRequest(u32 idx, u32 mode);
void MBi_CommChangeParentState(s32 p0, s32 p1, s32 p2);
void MBi_CommChangeParentStateCallbackOnly(void *a, void *b, void *c);
void MBi_CommParentCallback(int cmd, UnkArg_020d1418 *arg);
void MBi_CommParentRecvDataPerChild(u16 *p, u16 aid);
void MBi_CommParentRecvData(void *arg);
void MBi_CommParentSendMsg(u8 v, u32 arg);
int MBi_CommParentSendDLFileInfo(void);
void MBi_ReloadCache(MBiTaskInfo *cmd);
int MBi_CommParentSendBlock(void);
void MBi_CommParentSendData(void);
void MBi_calc_sendblock(u32 aid);
s32 MBi_calc_nextblock(s32 p0, s32 p1);
s32 IsChildAidValid(s32 p0);
void MBi_CommCallParentError(void *a, u16 v);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_MB_MB_PARENT_H */
