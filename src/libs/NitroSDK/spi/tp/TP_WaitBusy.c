#include <nitro/types.h>
#include <w188/tp.h>

#pragma thumb on
void TP_WaitBusy(u32 mask) {
    while (*(volatile u16 *)&sWork_tp.busy & mask) {
    }
}
#pragma thumb reset
