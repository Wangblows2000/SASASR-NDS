#include <nitro/types.h>

#pragma thumb on

typedef void (*IrqFn_w48)(void);

typedef struct {
    IrqFn_w48 fn;
    u32 enable;
    void *arg;
} UnkStruct_021296a0;

extern IrqFn_w48 OS_IRQTable[];
extern UnkStruct_021296a0 OSi_IrqCallbackInfo[];

IrqFn_w48 OS_GetIrqFunction(u32 mask) {
    s32 i;
    IrqFn_w48 *p = OS_IRQTable;
    for (i = 0; i < 22; i++, p++) {
        if (mask & 1) {
            s32 idx;
            if (i >= 8 && i <= 11) {
                idx = i - 8;
                return OSi_IrqCallbackInfo[idx].fn;
            } else if (i >= 3 && i <= 6) {
                idx = i + 1;
                return OSi_IrqCallbackInfo[idx].fn;
            } else {
                return *p;
            }
        }
        mask >>= 1;
    }
    return NULL;
}

#pragma thumb reset
