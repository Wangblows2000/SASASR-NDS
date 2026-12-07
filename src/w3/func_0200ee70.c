// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 v; } UnkHash;

extern u32 data_02114628;
extern UnkHash data_0211462c;
extern char data_02103e70[];

u32 func_0203b000(UnkHash *h, const char *s);

void func_0200ee70(UnkHash *out) {
    if (!(data_02114628 & 1)) {
        data_0211462c.v = func_0203b000(&data_0211462c, data_02103e70);
        data_02114628 |= 1;
    }
    *out = data_0211462c;
}

#pragma thumb reset
