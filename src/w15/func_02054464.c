#include <nitro/types.h>

#pragma thumb on

typedef void (*UnkFn_02054464)(void *self, s32 *msg);
typedef struct {
    UnkFn_02054464 *tab;
    u32 n;
} UnkEnt_02054464;

extern UnkEnt_02054464 data_02108a70[];

static inline UnkFn_02054464 Get_02054464(u16 hi, u16 lo) {
    return data_02108a70[hi].tab[lo];
}

void func_02054464(void *self, s32 *msg) {
    s32 v = *msg;
    Get_02054464((v >> 8) & 0xff, v & 0xff)(self, msg);
}

#pragma thumb reset
