#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 count;
    u16 pad2;
    u32 offset;
} UnkEnt_0208cadc;

extern UnkEnt_0208cadc *data_02120394[];
extern void *func_0208c6f4(s32 set, u16 count, s32 a2);
extern void *func_0208c84c(void *obj, s32 idx);
extern void func_0208ca74(s32 set, s32 idx, void *dst);

void *func_0208cadc(s32 set, s32 idx, s32 a2) {
    void *obj = func_0208c6f4(set, data_02120394[set][idx].count, a2);
    func_0208ca74(set, idx, func_0208c84c(obj, 0));
    return obj;
}

#pragma thumb reset
