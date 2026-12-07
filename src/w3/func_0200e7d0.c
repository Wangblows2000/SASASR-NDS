// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

extern u32 data_0211460c;
extern UnkHash data_02114608;
extern char data_02103d3c[];

u32 func_0203b000(UnkHash *h, const char *s);

void func_0200e7d0(UnkHash *out) {
    if (!(data_0211460c & 1)) {
        data_02114608.v = func_0203b000(&data_02114608, data_02103d3c);
        data_0211460c |= 1;
    }
    *out = data_02114608;
}

#pragma thumb reset
