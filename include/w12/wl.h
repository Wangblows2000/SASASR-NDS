#ifndef W12_WL_H
#define W12_WL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 pad0[0xd8];
    u32 unkd8;
} UnkStruct_wlsub;

typedef struct {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
} UnkStruct_wl;

u32 NetSession_GetPlayerMask(UnkStruct_wlsub *);
u32 NetSession_GetLocalPlayer(UnkStruct_wlsub *);
BOOL WfcLink_PollError(UnkStruct_wl *);
void WfcLink_HandleError(UnkStruct_wl *);
void WfcLink_AddPeer(UnkStruct_wl *, u32);
u32 DWC_GetMyAID(void);
u32 DWC_GetAIDBitmap(void);
u32 DWC_GetGroupID(void);

#ifdef __cplusplus
}
#endif
#endif
