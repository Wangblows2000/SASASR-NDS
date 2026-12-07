#ifndef W5_PARAM_H
#define W5_PARAM_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { u32 v; } UnkHash;
typedef struct {
    u8 pad0[0x50];
    u16 h50;
    u16 pad52;
    u32 f54;
    u32 f58;
    u8 b5c;
    u8 pad5d;
    u16 h5e;
} UnkStruct_Param;
#ifdef __cplusplus
}
#endif
#endif
