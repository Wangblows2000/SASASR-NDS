#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pools[2][0x400];     /* 0x000 */
    void *queues[2];        /* 0x800 */
    void *task;             /* 0x808 */
} UnkStruct_021203c8;

extern UnkStruct_021203c8 *data_021203c8;
extern void *func_0208d638(u32 size, s32 align);
extern void func_020d50b8(u32 v, void *dst, u32 size);
extern void *func_0208cb28(s32 n, void *start, u32 step);
extern void *func_0208e360(s32 a, void (*fn)(void *, void *), void *arg, s32 prio);
extern void func_0208dd8c(void *task, void *arg);

void func_0208dd28(void) {
    s32 i;
    data_021203c8 = func_0208d638(sizeof(UnkStruct_021203c8), 4);
    func_020d50b8(0x200, data_021203c8, 0x800);
    for (i = 0; i < 2; i++) {
        data_021203c8->queues[i] = func_0208cb28(0x40, data_021203c8->pools[i], 8);
    }
    data_021203c8->task = func_0208e360(1, func_0208dd8c, 0, 0xc8);
}

#pragma thumb reset
