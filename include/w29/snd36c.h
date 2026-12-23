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

extern UnkStruct_0212036c sState_util_step_bar;
extern UnkPair_w29 kPositions_util_step_bar[];

void DWCUtilObj_GetPosition(u32 h, s32 a, s32 *y, s32 *x);
void DWCUtilObj_SetPosition(u32 h, s32 a, s32 b, s32 c);
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));

#ifdef __cplusplus
}
#endif
#endif
