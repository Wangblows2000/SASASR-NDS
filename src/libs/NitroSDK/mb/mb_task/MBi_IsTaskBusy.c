#include <nitro/types.h>
typedef struct { u32 a; u32 b0 : 1; } UnkStruct_020d4714;
#pragma thumb on
BOOL MBi_IsTaskBusy(UnkStruct_020d4714 *p) {
    if (p->b0)
        return TRUE;
    return FALSE;
}
#pragma thumb reset
