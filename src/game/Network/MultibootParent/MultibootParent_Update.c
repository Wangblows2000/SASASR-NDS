#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 state;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_02040eb4;

extern u8 kMultibootGameInfo;
void MultibootParent_SendVolatileData(void);
s32 MB_StartParentFromIdle(u16 a);
BOOL MultibootParent_RegisterFile(UnkStruct_02040eb4 *p, void *data);
void OS_Terminate(void);
void MB_SetSendVolatCallback(void (*cb)(void), s32 b);
s32 MB_CommIsBootable(u16 aid);
s32 MB_CommResponseRequest(u16 aid, s32 a);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MB_DisconnectChild(u16 aid);
void MB_EndToIdle(void);

static inline BOOL AllReady(UnkStruct_02040eb4 *p) {
    u16 aid;
    if (p->f2 == 0) {
        return FALSE;
    }
    for (aid = 1; aid < 16; aid++) {
        if (p->f2 & (1 << aid)) {
            if (MB_CommIsBootable(aid) == 0) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

static inline void Stop(UnkStruct_02040eb4 *p) {
    if (p->state == 6 || p->state == 0) {
        return;
    }
    if (p->state == 5) {
        p->state = 0;
    } else {
        p->state = 6;
        MB_EndToIdle();
    }
}

BOOL MultibootParent_Update(UnkStruct_02040eb4 *p, u32 arg) {
    switch (p->state) {
    case 1:
        p->state = 2;
        if (MB_StartParentFromIdle(arg)) {
            p->state = 7;
        } else if (!MultibootParent_RegisterFile(p, &kMultibootGameInfo)) {
            OS_Terminate();
        }
        MB_SetSendVolatCallback(MultibootParent_SendVolatileData, 0);
        break;
    case 3:
        if (AllReady(p)) {
            u16 pending = 0;
            u16 aid;
            for (aid = 1; aid < 16; aid++) {
                s32 bit = 1 << aid;
                if (p->fa & bit) {
                    if (MB_CommResponseRequest(aid, 3) == 0) {
                        u16 mask = ~bit;
                        u32 e = OS_DisableInterrupts();
                        p->f2 &= mask;
                        p->f4 &= mask;
                        p->f6 &= mask;
                        p->f8 &= mask;
                        p->fa &= mask;
                        p->fc &= mask;
                        OS_RestoreInterrupts(e);
                        MB_DisconnectChild(aid);
                    } else {
                        pending |= (u16)bit;
                    }
                }
            }
            if (pending == 0) {
                p->state = 7;
            } else {
                p->state = 4;
            }
        }
        break;
    case 5:
        return FALSE;
    case 7:
        Stop(p);
        break;
    }
    return TRUE;
}

#pragma thumb reset
