#ifndef LIBS_DWC_UTIL_UTIL_RAKURAKU_CLIENT_H
#define LIBS_DWC_UTIL_UTIL_RAKURAKU_CLIENT_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_021202b4 UnkStruct_021202b4;

struct UnkStruct_021202b4 { u32 a, b, c; };

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sStatus_util_rakuraku_client[];

void DWCUtilRakuRakuClient_Start(void);
void DWCUtilRakuRakuClient_Stop(void);
s32 DWCUtilRakuRakuClient_GetResult(void);
void DWCUtilRakuRakuClient_SaveSettings(void);
void DWCUtilRakuRakuClient_OnStatus(const UnkStruct_021202b4 *src);
void DWCUtilRakuRakuClient_Alloc(s32 p0);
void DWCUtilRakuRakuClient_Free(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_RAKURAKU_CLIENT_H */
