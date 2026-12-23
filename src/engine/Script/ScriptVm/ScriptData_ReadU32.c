#include <nitro/types.h>
#pragma thumb on
u32 ScriptData_ReadU32(u8 **pp) {
    u32 b0 = *(*pp)++;
    u32 b1 = *(*pp)++;
    u32 b2 = *(*pp)++;
    u32 b3 = *(*pp)++;
    return (b3 << 24 | b2 << 16) | b1 << 8 | b0;
}
#pragma thumb reset
