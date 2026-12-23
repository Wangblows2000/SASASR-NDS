#include <nitro/types.h>
#include <w188/tp.h>

#pragma thumb on
void TP_WaitAllBusy(void) {
    while (*(volatile u16 *)&sWork_tp.busy != 0) {
    }
}
#pragma thumb reset
