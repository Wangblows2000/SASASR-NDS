#ifndef W29_SND35C_H
#define W29_SND35C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 f18;
    u8 f19;
    u8 f1a;
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 f1f;
} UnkStruct_0212035c;

extern UnkStruct_0212035c *sScrollBar_util_scroll_bar;

#ifdef __cplusplus
}
#endif
#endif
