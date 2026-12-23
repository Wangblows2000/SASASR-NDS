#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 a;
    u64 b;
    u32 sel;
} UnkStruct_02074c98;

void DWC_Auth_GetId(UnkStruct_02074c98 *p);

u64 DWCi_NasLogin_GetUserId(void) {
    UnkStruct_02074c98 s;
    DWC_Auth_GetId(&s);
    if (s.sel != 0) {
        return s.a;
    }
    return s.b;
}

#pragma thumb reset
