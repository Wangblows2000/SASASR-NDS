#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 *state; } UnkStruct_0212043c;
extern UnkStruct_0212043c data_0212043c;

BOOL func_0208fb90(void) {
    BOOL ret = FALSE;
    if (data_0212043c.state != 0 && *data_0212043c.state == 1) {
        ret = TRUE;
    }
    return ret;
}

#pragma thumb reset
