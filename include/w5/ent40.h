#ifndef W5_ENT40_H
#define W5_ENT40_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { u8 data[0xc]; } UnkStruct_Ent40_e;
typedef struct {
    u8 pad0[0x40];
    UnkStruct_Ent40_e e[0x40];
    u8 pad340[0x358 - 0x340];
    u64 v;
} UnkStruct_Ent40;
BOOL DWC_IsValidFriendData(UnkStruct_Ent40_e *e);
#ifdef __cplusplus
}
#endif
#endif
