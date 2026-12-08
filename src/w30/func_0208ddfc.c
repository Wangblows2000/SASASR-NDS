#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pools[2][0x400];     /* 0x000 */
    void *queues[2];        /* 0x800 */
    void *task;             /* 0x808 */
} UnkStruct_021203c8;

extern UnkStruct_021203c8 *data_021203c8;
extern void func_0208cb60(void *q, void *p);

void func_0208ddfc(u32 *o) {
    s32 idx = 0;
    *o = (*o & 0xc1fffcff) | 0x200;
    if ((u8 *)o >= data_021203c8->pools[1]) {
        idx = 1;
    }
    func_0208cb60(data_021203c8->queues[idx], o);
}

#pragma thumb reset
