#include <nitro/types.h>
typedef struct { u32 pad[3]; u8 *p; } UnkStruct_021295f0;
extern UnkStruct_021295f0 data_021295f0;
#pragma thumb on
BOOL func_020d3094(void) {
    BOOL f[3];
    f[0] = FALSE;
    f[1] = FALSE;
    f[2] = FALSE;
    if (*(u16 *)(data_021295f0.p + 0x528) == 1 && data_021295f0.p[0x50c] == 0)
        f[2] = TRUE;
    if (f[2] && *(u16 *)(data_021295f0.p + 0x526) == 0)
        f[1] = TRUE;
    if (f[1] && *(u16 *)(data_021295f0.p + 0x52a) != 0)
        f[0] = TRUE;
    return f[0];
}
#pragma thumb reset
