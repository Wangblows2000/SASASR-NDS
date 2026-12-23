#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 e);

void MI_StopDma(u32 ch) {
    s32 e = OS_DisableInterrupts();
    vu32 *cnt = (vu32 *)(0x040000b8 + ch * 12);
    *cnt &= 0xc5ffffff;
    *cnt &= 0x7fffffff;
    *cnt;
    *cnt;
    if (ch == 0) {
        vu32 *reg = (vu32 *)(0x040000b0 + ch * 12);
        reg[0] = 0;
        reg[1] = 0;
        reg[2] = 0x81400001;
    }
    OS_RestoreInterrupts(e);
}

#pragma thumb reset
