#ifndef LIBS_DWC_BASE_DWC_INIT_H
#define LIBS_DWC_BASE_DWC_INIT_H

#include <nitro/types.h>
#include "base.h"

typedef struct W60Str13_02075790 W60Str13_02075790;
typedef struct W60Str1e_02075790 W60Str1e_02075790;

#define DWC_INVALID_AID       0xff

struct W60Str13_02075790 {
    char s[0x13];
};

struct W60Str1e_02075790 {
    char s[0x1e];
};

#ifdef __cplusplus
extern "C" {
#endif

extern W60Str13_02075790 data_0210d3b4;
extern W60Str1e_02075790 data_0210d3c8;
extern u8 StatsServerHostname[];
extern u8 sInitState_dwc_init[];
extern char gcd_gamename[];

void DWC_InitForProduction(s32 p0, s32 p1, s32 p2, s32 p3);
s32 DWCi_Init(u32 a, const char *name, u32 c, u32 d, u32 e);
s32 DWCi_GetGameCode(void);
void DWCi_SetInitialized(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_BASE_DWC_INIT_H */
