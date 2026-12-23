#include <nitro/types.h>

#pragma thumb on

typedef struct Node_020a6fd0 {
    u8 pad0[0x4c];
    struct Node_020a6fd0 *next;
} Node_020a6fd0;

extern char data_021108f4[];
extern char data_021107d0[];
extern char data_02110908[];

void gpiAppendStringToBuffer(void *p, void *buf, const char *s);
void gpiAppendIntToBuffer(void *p, void *buf, u32 v);
int gpiSendFromBuffer(u8 **p, s32 sock, void *buf, s32 *out, s32 a, const char *tag);
s32 shutdown(s32 sock, s32 how);
s32 closesocket(s32 sock);
BOOL gsUdpEngineIsInitialized(void);
void gsUdpEngineRemoveMsgHandler(void *p);
BOOL gsUdpEngineNoMoreMsgHandlers(void);
BOOL gsUdpEngineNoApp(void);
void gsUdpEngineShutdown(void);
void gsifree(void *p);
void gpiRemoveOperation(u8 **p, void *n);
void gpiDestroyPeer(u8 **p, Node_020a6fd0 *n);
BOOL gpiProfileMap(u8 **p, void *cb, s32 arg);
BOOL gpiDisconnectCleanupProfile(u8 **p, void *it);

void gpiDisconnect(u8 **p, BOOL quit) {
    s32 tmp;
    u8 *o;
    s32 st;
    Node_020a6fd0 *n;
    Node_020a6fd0 *cur;
    o = *p;
    st = *(s32 *)(o + 0x1f4);
    if (st == 4)
        return;
    if (st != 0) {
        if (quit && st == 3) {
            gpiAppendStringToBuffer(p, o + 0x210, data_021108f4);
            gpiAppendIntToBuffer(p, o + 0x210, *(u32 *)(o + 0x198));
            gpiAppendStringToBuffer(p, o + 0x210, data_021107d0);
        }
        gpiSendFromBuffer(p, *(s32 *)(o + 0x1f0), o + 0x210, &tmp, 1, data_02110908);
        if (*(s32 *)(o + 0x1f0) != -1) {
            shutdown(*(s32 *)(o + 0x1f0), 2);
            closesocket(*(s32 *)(o + 0x1f0));
            *(s32 *)(o + 0x1f0) = -1;
        }
        *(s32 *)(o + 0x1f4) = 4;
        *(s32 *)(o + 0x19c) = 0;
        *(s32 *)(o + 0x1a0) = 0;
    }
    if (gsUdpEngineIsInitialized()) {
        gsUdpEngineRemoveMsgHandler(o + 0x220);
        if (gsUdpEngineNoMoreMsgHandlers() && gsUdpEngineNoApp())
            gsUdpEngineShutdown();
    }
    gsifree(*(void **)(o + 0x1f8));
    *(void **)(o + 0x1f8) = 0;
    gsifree(*(void **)(o + 0x208));
    *(void **)(o + 0x208) = 0;
    gsifree(*(void **)(o + 0x210));
    *(void **)(o + 0x210) = 0;
    gsifree(*(void **)(o + 0x5e0));
    *(void **)(o + 0x5e0) = 0;
    gsifree(*(void **)(o + 0x5f0));
    *(void **)(o + 0x5f0) = 0;
    while (*(void **)(o + 0x5c4) != 0)
        gpiRemoveOperation(p, *(void **)(o + 0x5c4));
    *(void **)(o + 0x5c4) = 0;
    n = *(Node_020a6fd0 **)(o + 0x5d4);
    while (n != 0) {
        cur = n;
        n = n->next;
        gpiDestroyPeer(p, cur);
    }
    *(void **)(o + 0x5d4) = 0;
    while (!gpiProfileMap(p, gpiDisconnectCleanupProfile, 0))
        ;
}

#pragma thumb reset
