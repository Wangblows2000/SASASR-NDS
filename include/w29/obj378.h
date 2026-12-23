#ifndef W29_OBJ378_H
#define W29_OBJ378_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8[3];
    u32 f14;
    u16 f18;
    u8 f1a;
    s8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
} UnkStruct_02120378;

extern UnkStruct_02120378 *sWork_util_message_box;

#ifdef __cplusplus
}
#endif
#endif
