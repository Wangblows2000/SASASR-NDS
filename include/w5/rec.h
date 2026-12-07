#ifndef W5_REC_H
#define W5_REC_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { u64 v; u8 name[0xc]; } UnkStruct_Rec;
typedef struct {
    u8 pad0[0x40];
    u8 ents[0x40][0xc];
    u8 pad340[0x360 - 0x340];
    UnkStruct_Rec tab[1];
} UnkStruct_RecOwner;
typedef struct { u32 pad0; UnkStruct_RecOwner *obj; } UnkStruct_RecHolder;
#ifdef __cplusplus
}
#endif
#endif
