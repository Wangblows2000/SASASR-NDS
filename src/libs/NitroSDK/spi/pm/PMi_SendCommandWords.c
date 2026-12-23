#include <nitro/types.h>

s32 PMi_SendCommandWordsAsync(const u32 *words, s32 n, u16 *data, void (*cb)(s32, void *, void *, u32), void *arg);
void PMi_DummyCallback(s32 result, void *arg, void *st, u32 x);
void OS_SpinWaitSysCycles(u32 cycles);

#pragma thumb on
void PMi_SendCommandWords(const u32 *words, s32 n) {
    volatile u32 result;
    for (;;) {
        result = 0xffff0000;
        while (PMi_SendCommandWordsAsync(words, n, NULL, PMi_DummyCallback, (void *)&result)) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        while (result == 0xffff0000) {
            OS_SpinWaitSysCycles(0x51d23);
        }
        if (result == 0) {
            break;
        }
        OS_SpinWaitSysCycles(0x51d23);
    }
}
#pragma thumb reset
