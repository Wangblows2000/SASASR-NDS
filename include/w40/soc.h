#ifndef W40_SOC_H
#define W40_SOC_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* allocator table (pointer at data_021136cc): alloc at +0x18, free at +0x1c */
typedef struct {
    u8 pad[0x18];
    void *(*alloc)(u32 size);
    void (*free)(void *p);
} UnkStruct_021136cc;

extern UnkStruct_021136cc *data_021136cc;

#ifdef __cplusplus
}
#endif
#endif
