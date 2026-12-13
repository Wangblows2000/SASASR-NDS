// flags: -O2 -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
#include "w187/sndcmd.h"

extern u32 *data_0212b6a0;
extern u32 data_02129bc0[];
void func_020d96c4(void);
void func_020d9840(void);

#pragma thumb on
void func_020d92f8(void) {
    s32 i;
    W187SndCmd *p;
    func_020d96c4();
    p = data_02129e40;
    data_02129b64.freeHead = p;
    for (i = 0; i < 255; i++) { data_02129e40[i].next = &data_02129e40[i + 1]; }
    data_02129e40[255].next = NULL;
    data_02129b64.freeTail = &data_02129e40[255];
    data_02129b64.resHead = NULL;
    data_02129b64.resTail = NULL;
    data_02129b64.count = 0;
    data_02129b64.rd = 0;
    data_02129b64.wr = 0;
    data_02129b64.total = 1;
    data_02129b64.tag = 0;
    data_0212b6a0 = data_02129bc0;
    func_020d9840();
    {
        W187SndCmd *cmd = func_020d941c(1);
        if (cmd != NULL) {
            cmd->id = 0x1d;
            cmd->a = (u32)data_0212b6a0;
            func_020d947c(cmd);
            func_020d94a4(1);
        }
    }
}
#pragma thumb reset
