#ifndef W12_SNDENT_H
#define W12_SNDENT_H
#include <nitro/types.h>
#include <w1/handle.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_sndent_e;

typedef struct {
    u8 pad[0x10];
    void *f10;
} UnkStruct_sndent_sub;

typedef struct {
    u8 pad[0xa8];
    UnkStruct_sndent_sub *fa8;
    s32 fac;
    s32 fb0;
    UnkStruct_sndent_e **fb4;
    UnkStruct_Handle4 fb8;
} UnkStruct_sndent;

u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);

#ifdef __cplusplus
}
#endif
#endif
