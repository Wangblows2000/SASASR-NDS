#ifndef GAME_NETWORK_WFSSHARE_H
#define GAME_NETWORK_WFSSHARE_H

#include <nitro/types.h>
#include "base.h"

typedef struct NetHeap NetHeap;
typedef struct WfsShare WfsShare;

typedef enum WfsShareState {
    WFS_SHARE_IDLE = 0,
    WFS_SHARE_BEGIN = 1,
    WFS_SHARE_WAIT_LINK_STATE = 2,
    WFS_SHARE_WAIT_WFS_STATE = 3,
    WFS_SHARE_START_WFS = 4,
    WFS_SHARE_READY = 5,
    WFS_SHARE_WAIT_LINK_STATE_4 = 6
} WfsShareState;

struct WfsShare {
    /* 000 */ NetHeap *heap;  /* first field, the allocator callback gets the object as its argument */
    /* 004 */ s32 state;  /* WfsShareState; the boot code of a guest waits for 5 */
    /* 008 */ s32 nextState;  /* state after a wait */
    /* 00c */ s32 waitLinkState;  /* used in state 2, never set */
    /* 010 */ s32 waitWfsState;  /* 2 = WFS ready */
    /* 014 */ u8 isLinkReady;
    /* 015 */ u8 isWfsStarted;  /* written only */
    /* 016 */ u8 isParent;  /* 1 host, 0 downloaded guest */
    /* 017 */ u8 pad_17;
    /* 018 */ s32 packetSize;  /* 0x100, wanted size; given to WFS again when WFS reports another one */
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 sWfsLoggedLinkState;
extern s32 sWfsLoggedWaitState;
extern u8 gWfsPacketReceived[];

void WfsShare_StateCallback(void);
s32 WfsShare_Allocate(void **p, void *b, void *c);
void WfsShare_OnParentLinkReady(u8 *p0);
void WfsShare_OnChildLinkReady(u8 *p0);
void WfsShare_StartParent(u8 *p0);
void WfsShare_StartChild(u8 *p0);
s32 WfsShare_ctor(u8 *p0, s32 p1);
void WfsShare_GetCurrentBitmap(void);
void WfsShare_GetBusyBitmap(void);
s32 WfsShare_HasReceivedPacket(void);
void WfsShare_Begin(u8 *p0, s32 p1);
void WfsShare_End(u8 *p0);
void WfsShare_Update(WfsShare *p);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_WFSSHARE_H */
