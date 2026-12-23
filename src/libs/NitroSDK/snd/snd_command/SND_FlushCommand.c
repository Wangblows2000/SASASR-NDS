#include <nitro/types.h>

typedef struct {
    u32 _0;
    u32 _4;
    u32 cur;      /* 0x08 */
    u32 curLen;   /* 0x0c */
    u32 _10;
    u32 _14;
    s32 wr;       /* 0x18 */
    s32 count;    /* 0x1c */
    s32 total;    /* 0x20 */
} UnkStruct_020d94a4;

extern UnkStruct_020d94a4 sWork_snd_command;
extern u32 sWaitingCommandListQueue[];
extern u8 sCommandArray[];
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void SND_RecvCommandReply(u32 wait);
void DC_FlushRange(void *p, u32 size);
s32 PXI_SendWordByFifo(u32 cmd, u32 data, u32 x);
void RequestCommandProc(void);

#pragma thumb on
BOOL SND_FlushCommand(u32 flags) {
    UnkStruct_020d94a4 *st;
    u32 e = OS_DisableInterrupts();

    st = &sWork_snd_command;

    if (st->cur == 0) {
        OS_RestoreInterrupts(e);
        return TRUE;
    }
    if (st->count >= 8) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        do {
            SND_RecvCommandReply(1);
        } while (st->count >= 8);
        if (st->cur == 0) {
            OS_RestoreInterrupts(e);
            return TRUE;
        }
    }
    DC_FlushRange(sCommandArray, 0x1800);
    if (PXI_SendWordByFifo(7, st->cur, 0) < 0) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(e);
            return FALSE;
        }
        while (st->count >= 8 || PXI_SendWordByFifo(7, st->cur, 0) < 0) {
            OS_RestoreInterrupts(e);
            SND_RecvCommandReply(0);
            e = OS_DisableInterrupts();
            DC_FlushRange(sCommandArray, 0x1800);
            if (st->cur == 0) {
                OS_RestoreInterrupts(e);
                return TRUE;
            }
        }
    }
    sWaitingCommandListQueue[st->wr] = st->cur;
    if (++st->wr > 8) {
        st->wr = 0;
    }
    st->cur = 0;
    st->curLen = 0;
    st->count++;
    st->total++;
    OS_RestoreInterrupts(e);
    if (flags & 2) {
        RequestCommandProc();
    }
    return TRUE;
}
#pragma thumb reset
