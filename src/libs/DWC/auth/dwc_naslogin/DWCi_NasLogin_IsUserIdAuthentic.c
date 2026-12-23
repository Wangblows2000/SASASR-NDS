#include <nitro/types.h>

typedef struct {
    u32 unk0[4];
    u32 unk10;
} UnkStruct_02074c98;

void DWC_Auth_GetId(UnkStruct_02074c98 *p);

#pragma thumb on
u32 DWCi_NasLogin_IsUserIdAuthentic(void) {
    UnkStruct_02074c98 s;
    DWC_Auth_GetId(&s);
    return s.unk10;
}
#pragma thumb reset
