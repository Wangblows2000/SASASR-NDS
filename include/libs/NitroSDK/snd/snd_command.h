#ifndef LIBS_NITROSDK_SND_SND_COMMAND_H
#define LIBS_NITROSDK_SND_SND_COMMAND_H

#include <nitro/types.h>
#include "base.h"

typedef struct SNDCommand SNDCommand;
typedef struct SNDCommandWork SNDCommandWork;

#define SND_COMMAND_NUM            256
#define SND_COMMAND_NOBLOCK        0
#define SND_COMMAND_BLOCK          1     /* wait until it can be done */
#define SND_COMMAND_IMMEDIATE      2     /* after the flush ask the ARM7 to process the queue now */

struct SNDCommand {
    /* 000 */ struct SNDCommand *next;  /* free, reserve or sent list */
    /* 004 */ s32 id;  /* SNDCommandID */
    /* 008 */ u32 arg[4];
};

struct SNDCommandWork {
    /* 000 */ SNDCommand *freeList;
    /* 004 */ u32 finishedTag;  /* tag of the last collected list, compared with SNDSharedWork.finishCommandTag */
    /* 008 */ SNDCommand *reserveList;  /* pushed, not yet flushed */
    /* 00c */ SNDCommand *reserveListEnd;
    /* 010 */ SNDCommand *freeListEnd;
    /* 014 */ s32 waitingQueueRead;  /* 0..8 */
    /* 018 */ s32 waitingQueueWrite;  /* 0..8 */
    /* 01c */ s32 waitingListCount;  /* at most 8 */
    /* 020 */ u32 currentTag;  /* tag that the next flushed list gets; starts at 1 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern SNDCommandWork sWork_snd_command;
extern u32 sWaitingCommandListQueue[];
extern u32 sSharedWork[];
extern SNDCommand sCommandArray[256];
extern u8 SNDi_SharedWork[];

void SND_CommandInit(void);
SNDCommand *SND_RecvCommandReply(u32 flags);
SNDCommand *SND_AllocCommand(u32 flags);
void SND_PushCommand(SNDCommand *cmd);
BOOL SND_FlushCommand(u32 flags);
void SND_WaitForCommandProc(u32 tag);
s32 SND_GetCurrentCommandTag(void);
BOOL SND_IsFinishedCommandTag(u32 tag);
s32 SND_CountFreeCommand(void);
s32 SND_CountReservedCommand(void);
s32 SND_CountWaitingCommand(void);
void PxiFifoCallback_snd_command(s32 p0, s32 p1);
void InitPXI_snd_command(void);
void RequestCommandProc(void);
s32 AllocCommand(void);
s32 IsCommandAvailable(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SND_SND_COMMAND_H */
