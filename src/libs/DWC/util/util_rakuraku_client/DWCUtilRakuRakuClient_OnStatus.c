#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 a, b, c; } UnkStruct_021202b4;
extern UnkStruct_021202b4 *sStatus_util_rakuraku_client;

void DWCUtilRakuRakuClient_OnStatus(const UnkStruct_021202b4 *src) {
    *sStatus_util_rakuraku_client = *src;
}

#pragma thumb reset
