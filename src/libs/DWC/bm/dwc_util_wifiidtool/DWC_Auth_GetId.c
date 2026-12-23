#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;
    u64 f8;
    u16 f10;
    u16 f12;
} UnkStruct_02073dec;

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void DWCi_BM_GetWiFiInfo(UnkStruct_02073dec *p);

void DWC_Auth_GetId(UnkStruct_02074c98 *out) {
    UnkStruct_02073dec cur;
    DWCi_BM_GetWiFiInfo(&cur);
    out->a = cur.f0;
    out->b = cur.f8;
    if (cur.f0 == 0) {
        out->sel = 0;
    } else {
        out->sel = 1;
    }
}

#pragma thumb reset
