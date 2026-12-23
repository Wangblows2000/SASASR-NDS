#ifndef LIBS_DWC_BASE_DWC_ACCOUNT_H
#define LIBS_DWC_BASE_DWC_ACCOUNT_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/friend/dwc_friend.h"

typedef struct DWCFriendData DWCFriendData;
typedef struct DWCUserData DWCUserData;
typedef struct FriendRoster FriendRoster;
typedef struct UnkStruct_020751f8 UnkStruct_020751f8;

#define DWC_ACC_FLAG_TYPE_MASK        0x03
#define DWC_ACC_FLAG_BUDDY            0x04
#define DWC_ACC_FLAG_REVERSE_BUDDY    0x08  /* the friend has this console in his list (GameSpy answer) */
#define DWC_ACC_FLAG_WAS_MUTUAL       0x10  /* 4 and 8 were set together once */
#define DWC_ACC_FLAG_REQUEST_SENT     0x20  /* buddy request sent in this session */
#define DWC_ALLOCTYPE_GS     9            /* category of all GameSpy allocations; 2 is used by DWCi_Init */
#define DWC_ALLOC_GAMESPY     4       /* heap id given to DWC_Alloc and DWC_Free */

struct DWCUserData {
    /* 000 */ u32 size;  /* 0x40 */
    /* 004 */ DWCFriendData tempLoginId;  /* type 1, made at creation */
    /* 010 */ DWCFriendData loginId;  /* type 1 after the first login, else type 0 */
    /* 01c */ s32 gsProfileId;  /* 0 before the first login */
    /* 020 */ u32 flags;  /* bit 0 dirty: must be saved */
    /* 024 */ u32 gameCode;  /* four letters, first in the high byte */
    /* 028 */ u32 reserved[5];
    /* 03c */ u32 crc;  /* CRC32 (edb88320h) of the first 3ch bytes */
};

struct UnkStruct_020751f8 {
    u8 pad0[0x3c];
    s32 f3c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s8 data_0210d338[];
extern char data_0210d35c[];

BOOL DWCi_Acc_SetMaskBits(u32 *p, u32 v, s32 shift, u32 mask);
u64 DWCi_Acc_GetUserId(const u32 *p);
s32 DWCi_Acc_GetPlayerId(u8 *p0);
u64 DWCi_Acc_GetFriendKey(const u32 *p);
s32 DWCi_Acc_GetGsProfileId(u8 *p0);
void DWCi_Acc_SetUserId(u8 *p0, s32 p1, s32 p2);
void DWCi_Acc_SetPlayerId(u8 *p0, s32 p1);
void DWCi_Acc_SetFriendKey(u8 *p0, s32 p1, s32 p2);
void DWCi_Acc_SetGsProfileId(u8 *p0, s32 p1);
s32 DWCi_Acc_GetFlags(u8 *p0);
s32 DWCi_Acc_GetFlag_DataType(void);
s32 DWCi_Acc_IsMutualBuddy(s32 p0);
s32 DWC_IsBuddyFriendData(s32 p0);
s32 DWCi_Acc_IsLostBuddy(void);
s32 DWCi_Acc_IsReverseBuddy(void);
s32 DWCi_Acc_IsBuddyRequestSent(void);
void DWC_GetFriendDataType(void);
void DWCi_Acc_SetFlags(s32 p0, s32 p1);
void DWCi_Acc_SetFlag_DataType(void *o, s32 v);
void DWCi_SetBuddyFriendData(void *o);
void DWCi_Acc_ClearBuddyFlags(s32 p0);
void DWCi_Acc_SetReverseBuddy(void *o, BOOL on);
void DWCi_Acc_SetWasMutualBuddy(void *o, BOOL on);
void DWCi_Acc_SetBuddyRequestSent(void *o, BOOL on);
u64 DWC_Acc_CreateFriendKey(u32 id, u32 key, s32 mode);
void DWC_CheckFriendKey(u8 *p0, s32 p1, s32 p2);
BOOL DWC_Acc_CheckFriendKey(u64 v, u32 key, s32 mode);
u32 DWC_Acc_FriendKeyToGsProfileId(u64 v, u32 key);
void DWCi_Acc_U64ToString32(u64 v, s32 bits, char *out);
void DWCi_Acc_LoginIdToUserName(void *o, u32 ip, char *out);
void DWCi_Acc_CreateUserData(DWCUserData *c, u32 x);
void DWCi_Acc_CreateTempLoginId(void *p);
BOOL DWCi_Acc_CheckConsoleUserId(void *o);
s32 DWCi_Acc_IsValidLoginId(void);
void DWCi_Acc_IsAuthentic(s32 p0);
s32 DWC_IsValidFriendData(void);
void DWCi_Acc_IsValidFriendData(void);
void DWC_CreateUserData(s32 p0);
BOOL DWC_CheckUserData(UnkStruct_020751f8 *c);
BOOL DWC_CheckValidConsole(u8 *c);
BOOL DWC_CheckHasProfile(u8 *o);
void DWCi_Acc_SetLoginIdToUserData(DWCUserData *c, const DWCFriendData *id, u32 x);
void DWC_CheckDirtyFlag(void);
BOOL DWCi_Acc_IsDirty(const u8 *o);
void DWC_ClearDirtyFlag(void);
void DWCi_Acc_ClearDirty(DWCUserData *c);
u64 DWC_GetFriendKey(void *o);
s32 DWC_GetGsProfileId(FriendRoster *c, void *p);
u64 DWC_CreateFriendKey(u8 *o);
void DWC_CreateFriendKeyToken(s32 p0, s32 p1, s32 p2);
void DWC_CreateExchangeToken(FriendRoster *c, DWCFriendData *id);
void DWC_SetGsProfileId(s32 p0, s32 p1);
void DWC_LoginIdToUserName(u8 *p0, s32 p1, s32 p2);
BOOL DWC_IsEqualFriendData(void *a, void *b);

#ifdef __cplusplus
}
#endif

#ifdef PLATFORM_DC
/* The Dreamcast port has no Nintendo WFC library: no profile exists and no friend record is ever
   valid. The saved roster keeps its layout and stays empty. */
static inline s32 DcNoWfc_DWC_IsValidFriendData(const void *a) { return 0; }
static inline BOOL DcNoWfc_DWC_IsEqualFriendData(const void *a, const void *b) { return FALSE; }
static inline s32 DcNoWfc_DWC_GetFriendDataType(const void *a) { return 0; }
static inline u64 DcNoWfc_DWC_GetFriendKey(const void *a) { return 0; }
static inline s32 DcNoWfc_DWC_GetGsProfileId(const void *user, const void *a) { return 0; }
static inline u64 DcNoWfc_DWC_CreateFriendKey(const void *a) { return 0; }
static inline void DcNoWfc_DWC_CreateFriendKeyToken(void *a, u64 key) { ((u32 *)a)[0] = ((u32 *)a)[1] = ((u32 *)a)[2] = 0; }
static inline void DcNoWfc_DWC_CreateExchangeToken(const void *user, void *a) { ((u32 *)a)[0] = ((u32 *)a)[1] = ((u32 *)a)[2] = 0; }
static inline BOOL DcNoWfc_DWC_CheckFriendKey(const void *user, u64 key) { return FALSE; }
static inline void DcNoWfc_DWC_CreateUserData(s32 user) {  }
static inline BOOL DcNoWfc_DWC_CheckUserData(const void *a) { return FALSE; }
static inline BOOL DcNoWfc_DWC_CheckHasProfile(const void *a) { return FALSE; }
static inline BOOL DcNoWfc_DWC_CheckValidConsole(const void *a) { return FALSE; }
static inline void DcNoWfc_DWC_ClearDirtyFlag(const void *a) {  }
static inline s32 DcNoWfc_DWCi_Acc_IsMutualBuddy(s32 a) { return 0; }
static inline s32 DcNoWfc_DWCi_Acc_IsLostBuddy(const void *a) { return 0; }
static inline void DcNoWfc_DWCi_Acc_ClearBuddyFlags(s32 a) {  }
#define DWC_IsValidFriendData DcNoWfc_DWC_IsValidFriendData
#define DWC_IsEqualFriendData DcNoWfc_DWC_IsEqualFriendData
#define DWC_GetFriendDataType DcNoWfc_DWC_GetFriendDataType
#define DWC_GetFriendKey DcNoWfc_DWC_GetFriendKey
#define DWC_GetGsProfileId DcNoWfc_DWC_GetGsProfileId
#define DWC_CreateFriendKey DcNoWfc_DWC_CreateFriendKey
#define DWC_CreateFriendKeyToken DcNoWfc_DWC_CreateFriendKeyToken
#define DWC_CreateExchangeToken DcNoWfc_DWC_CreateExchangeToken
#define DWC_CheckFriendKey DcNoWfc_DWC_CheckFriendKey
#define DWC_CreateUserData DcNoWfc_DWC_CreateUserData
#define DWC_CheckUserData DcNoWfc_DWC_CheckUserData
#define DWC_CheckHasProfile DcNoWfc_DWC_CheckHasProfile
#define DWC_CheckValidConsole DcNoWfc_DWC_CheckValidConsole
#define DWC_ClearDirtyFlag DcNoWfc_DWC_ClearDirtyFlag
#define DWCi_Acc_IsMutualBuddy DcNoWfc_DWCi_Acc_IsMutualBuddy
#define DWCi_Acc_IsLostBuddy DcNoWfc_DWCi_Acc_IsLostBuddy
#define DWCi_Acc_ClearBuddyFlags DcNoWfc_DWCi_Acc_ClearBuddyFlags
#endif

#endif /* LIBS_DWC_BASE_DWC_ACCOUNT_H */
