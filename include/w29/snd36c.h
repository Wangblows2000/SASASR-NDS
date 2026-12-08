#ifndef W29_SND36C_H
#define W29_SND36C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 f0;
    u32 *f4;
} UnkStruct_0212036c;

typedef struct {
    u16 a;
    u16 b;
} UnkPair_w29;

extern UnkStruct_0212036c data_0212036c;
extern UnkPair_w29 data_020fdd9e[];

void func_0208ca1c(u32 h, s32 a, s32 *y, s32 *x);
void func_0208c940(u32 h, s32 a, s32 b, s32 c);
void func_0208e3c4(void *task, void (*fn)(void *));

#ifdef __cplusplus
}
#endif
#endif
