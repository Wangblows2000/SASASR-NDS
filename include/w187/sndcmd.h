#ifndef W187_SNDCMD_H
#define W187_SNDCMD_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W187SndCmd {
    struct W187SndCmd *next; /* 0x00 */
    u32 id;                  /* 0x04 */
    u32 a;                   /* 0x08 */
    u32 b;                   /* 0x0c */
    u32 c;                   /* 0x10 */
    u32 d;                   /* 0x14 */
} W187SndCmd;

typedef struct {
    W187SndCmd *freeHead;    /* 0x00 */
    u32 tag;                 /* 0x04 */
    W187SndCmd *resHead;     /* 0x08 */
    W187SndCmd *resTail;     /* 0x0c */
    W187SndCmd *freeTail;    /* 0x10 */
    s32 rd;                  /* 0x14 */
    s32 wr;                  /* 0x18 */
    s32 count;               /* 0x1c */
    s32 total;               /* 0x20 */
} W187SndCmdWork;

extern W187SndCmdWork sWork_snd_command;
extern W187SndCmd *sWaitingCommandListQueue[];
extern W187SndCmd sCommandArray[256];

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
W187SndCmd *SND_RecvCommandReply(u32 flags);
W187SndCmd *SND_AllocCommand(u32 flags);
void SND_PushCommand(W187SndCmd *cmd);
BOOL SND_FlushCommand(u32 flags);
u32 SNDi_GetFinishedCommandTag(void);

#ifdef __cplusplus
}
#endif
#endif
