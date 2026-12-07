// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

extern u32 data_02114624;
extern UnkHash data_02114620;
extern char data_02103dcc[];

u32 func_0203b000(UnkHash *h, const char *s);

void func_0200ed5c(UnkHash *out) {
    if (!(data_02114624 & 1)) {
        data_02114620.v = func_0203b000(&data_02114620, data_02103dcc);
        data_02114624 |= 1;
    }
    *out = data_02114620;
}

#pragma thumb reset
