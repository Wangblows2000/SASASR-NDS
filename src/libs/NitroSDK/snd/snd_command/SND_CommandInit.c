// flags: -O2 -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
#include "w187/sndcmd.h"

extern u32 *SNDi_SharedWork;
extern u32 sSharedWork[];
void InitPXI_snd_command(void);
void SNDi_InitSharedWork(void);

#pragma thumb on
void SND_CommandInit(void) {
    s32 i;
    W187SndCmd *p;
    InitPXI_snd_command();
    p = sCommandArray;
    sWork_snd_command.freeHead = p;
    for (i = 0; i < 255; i++) { sCommandArray[i].next = &sCommandArray[i + 1]; }
    sCommandArray[255].next = NULL;
    sWork_snd_command.freeTail = &sCommandArray[255];
    sWork_snd_command.resHead = NULL;
    sWork_snd_command.resTail = NULL;
    sWork_snd_command.count = 0;
    sWork_snd_command.rd = 0;
    sWork_snd_command.wr = 0;
    sWork_snd_command.total = 1;
    sWork_snd_command.tag = 0;
    SNDi_SharedWork = sSharedWork;
    SNDi_InitSharedWork();
    {
        W187SndCmd *cmd = SND_AllocCommand(1);
        if (cmd != NULL) {
            cmd->id = 0x1d;
            cmd->a = (u32)SNDi_SharedWork;
            SND_PushCommand(cmd);
            SND_FlushCommand(1);
        }
    }
}
#pragma thumb reset
