#ifndef W29_MB37C_H
#define W29_MB37C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_0212037c;

extern UnkStruct_0212037c *data_0212037c;

s32 func_020d1334(u16 aid, s32 a);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d4270(u16 aid);

#ifdef __cplusplus
}
#endif
#endif
