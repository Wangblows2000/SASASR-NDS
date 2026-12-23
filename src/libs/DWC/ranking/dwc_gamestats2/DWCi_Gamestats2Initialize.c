#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

extern char data_0210ea94[];
extern char data_0210eabc[];
extern char data_0210eae0[];
extern char *sServerUrl_dwc_gamestats2;

char *strncpy(char *dst, const char *src, u32 n);
u32 strtoul(const char *s, char **end, s32 base);
void DWCi_Gamestats2SetKey(u8 *p, char *s, u32 a, u32 b, u32 c, u32 d);
void DWC_InitGHTTP(u32 v);

void DWCi_Gamestats2Initialize(s32 mode, u8 *cfg) {
    char name[21];
    char tmp[9] = {0};
    u32 a;
    u32 b;
    u32 c;
    u32 d;

    sWork_dwc_gamestats2.unk8 = -1;
    sWork_dwc_gamestats2.unk54 = 0;
    sWork_dwc_gamestats2.unk58 = 0;
    sWork_dwc_gamestats2.unk5c = 0;
    sWork_dwc_gamestats2.unk60 = 0;
    sWork_dwc_gamestats2.unk64 = 0;
    switch (mode) {
    case 0:
        sServerUrl_dwc_gamestats2 = data_0210ea94;
        break;
    case 1:
        sServerUrl_dwc_gamestats2 = data_0210eabc;
        break;
    case 2:
        sServerUrl_dwc_gamestats2 = data_0210eae0;
        break;
    }
    strncpy(name, (char *)cfg, 0x14);
    name[20] = 0;
    a = strtoul(strncpy(tmp, (char *)cfg + 0x14, 8), 0, 0x10);
    b = strtoul(strncpy(tmp, (char *)cfg + 0x1c, 8), 0, 0x10);
    c = strtoul(strncpy(tmp, (char *)cfg + 0x24, 8), 0, 0x10);
    d = strtoul(strncpy(tmp, (char *)cfg + 0x2c, 8), 0, 0x10);
    DWCi_Gamestats2SetKey(cfg + 0x34, name, a, b, c, d);
    DWC_InitGHTTP(0);
    sWork_dwc_gamestats2.state = 3;
    sWork_dwc_gamestats2.unk4 = 1;
}

#pragma thumb reset
