#include <nitro/types.h>
#include <w40/soc.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xac];
    volatile s16 flags;
    s8 block;
    s8 type;
} UnkStruct_020b7110;

typedef struct {
    int f0;
    int f4;
} UnkStruct_020b7110_cnt;

extern UnkStruct_020b7110_cnt SOCLiSocketCount;

UnkStruct_020b7110 *SOCLi_StartupSocket(void *cfg);
void *SOCLi_CreateCommandPacket(void (*cb)(void), void *s, int flags);
void SOCLi_ExecCommandPacketInCtrlPipe(UnkStruct_020b7110 *s, void *m);
void SOCLi_CreateSocketCallBack(void);

static inline BOOL IsOpen(UnkStruct_020b7110 *s) {
    BOOL r = FALSE;
    if (s != NULL) {
        if ((s->flags & 1) != 0) {
            r = TRUE;
        } else {
            r = FALSE;
        }
    }
    return r;
}

static inline BOOL IsStream(UnkStruct_020b7110 *s) {
    BOOL ok = TRUE;
    if (s->type != 0 && s->type != 4) {
        ok = FALSE;
    }
    return ok;
}

int SOCL_CreateSocket(void *cfg) {
    UnkStruct_020b7110 *s;
    if (SOCLiConfigPtr == NULL) {
        return -39;
    }
    s = SOCLi_StartupSocket(cfg);
    if (s == NULL) {
        return -49;
    }
    SOCLi_ExecCommandPacketInCtrlPipe(s, SOCLi_CreateCommandPacket(SOCLi_CreateSocketCallBack, s, 1));
    if (IsOpen(s) != FALSE) {
        if (IsStream(s) != FALSE) {
            SOCLiSocketCount.f0++;
        } else {
            SOCLiSocketCount.f4++;
        }
    }
    return (int)s;
}

#pragma thumb reset
