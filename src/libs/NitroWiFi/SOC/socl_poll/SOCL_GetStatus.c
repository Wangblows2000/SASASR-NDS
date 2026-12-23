#include <nitro/types.h>

typedef struct {
    u8 pad[8];
    u8 state;
    u8 pad2[0xa3];
    volatile s16 flags;
    u8 pad3;
    s8 type;
} UnkStruct_Sock;

s32 SOCL_SocketIsInvalid(UnkStruct_Sock *s);
s32 SOCLi_GetReadBufferOccpiedSize(UnkStruct_Sock *s);
s32 SOCLi_GetWriteBufferFreeSize(UnkStruct_Sock *s);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

#pragma thumb on

static inline BOOL IsTcp(UnkStruct_Sock *s) {
    s8 t = s->type;
    BOOL r = TRUE;
    if (t != 0 && t != 4) {
        r = FALSE;
    }
    return r;
}

s32 SOCL_GetStatus(UnkStruct_Sock *s) {
    s32 r = 0;
    u32 e;

    if (SOCL_SocketIsInvalid(s)) {
        r |= 0x80;
    } else {
        if (s->flags & 0x40) {
            r |= 0x20;
        }
        if (s->type == 1 || (s->flags & 4)) {
            e = OS_DisableInterrupts();
            if (SOCLi_GetReadBufferOccpiedSize(s) > 0) {
                r |= 1;
            }
            if (SOCLi_GetWriteBufferFreeSize(s) > 0) {
                r |= 8;
            }
            OS_RestoreInterrupts(e);
        }
        if (IsTcp(s)) {
            if ((s->flags & 4) && s->state != 4 && !(r & 1)) {
                s->flags &= ~6;
            }
            if (!(s->flags & 2) && !(s->flags & 4)) {
                r |= 0x40;
            }
        }
    }
    return r;
}

#pragma thumb reset
