#ifndef W7_BITS3C_H
#define W7_BITS3C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct UnkStruct_Bits3c {
    u8 pad0[0x38];
    u32 x0 : 14;
    u32 b14 : 1;
    u32 x15 : 17;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 c : 4;
} UnkStruct_Bits3c;
#ifdef __cplusplus
}
#endif
#endif
