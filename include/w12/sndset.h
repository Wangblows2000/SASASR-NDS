#ifndef W12_SNDSET_H
#define W12_SNDSET_H
#include <nitro/types.h>
#include <w1/handle.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 pad0[0x9c];
    UnkStruct_Handle4 key;
    u8 padA0[0xcc - 0xa0];
} UnkStruct_sndset_item;

typedef struct {
    s32 count;
    u8 used[4];
    UnkStruct_sndset_item items[2];
} UnkStruct_sndset;

#ifdef __cplusplus
}
#endif
#endif
