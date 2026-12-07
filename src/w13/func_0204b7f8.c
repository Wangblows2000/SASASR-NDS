#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; } UnkEnt_0204b7f8;
extern UnkEnt_0204b7f8 data_021184c8[];
u32 func_020e378c(const char *);
u32 func_02060de8(const char *, u32, u32);
BOOL func_0204b7f8(const char *s) {
    u32 crc;
    s32 i;
    crc = func_02060de8(s, func_020e378c(s), 0x04c11db7);
    for (i = 0; i < 1; i++) {
        if (crc == data_021184c8[i].f0 && data_021184c8[i].f4 == 1) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
