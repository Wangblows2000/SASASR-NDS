#include <nitro/types.h>
#include <w188/pm.h>

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void PMi_SendPxiData(u32 word);

#pragma thumb on
s32 PMi_SendCommandWordsAsync(const u32 *words, s32 n, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg) {
    u32 e = OS_DisableInterrupts();
    s32 i;

    if (sWork_pm.busy) {
        OS_RestoreInterrupts(e);
        return 1;
    }
    sWork_pm.busy = 1;
    sWork_pm.data = data;
    sWork_pm.cb = cb;
    sWork_pm.cbArg = arg;
    for (i = 0; i < n; i++) {
        PMi_SendPxiData(words[i]);
    }
    OS_RestoreInterrupts(e);
    return 0;
}
#pragma thumb reset
