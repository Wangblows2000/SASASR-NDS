#include <nitro/types.h>

#pragma thumb on

typedef void (*IrqFn_w48)(void);

typedef struct {
    IrqFn_w48 fn;
    u32 enable;
    void *arg;
} UnkStruct_021296a0;

extern IrqFn_w48 data_027e0000[];
extern UnkStruct_021296a0 data_021296a0[];

void func_020d6360(u32 mask, IrqFn_w48 fn) {
    s32 i;
    for (i = 0; i < 22; i++) {
        if (mask & 1) {
            UnkStruct_021296a0 *info = NULL;
            s32 idx;
            if (i >= 8 && i <= 11) {
                idx = i - 8;
                info = &data_021296a0[idx];
            } else if (i >= 3 && i <= 6) {
                idx = i + 1;
                info = &data_021296a0[idx];
            } else {
                data_027e0000[i] = fn;
            }
            if (info) {
                info->fn = fn;
                info->arg = NULL;
                info->enable = TRUE;
            }
        }
        mask >>= 1;
    }
}

#pragma thumb reset
