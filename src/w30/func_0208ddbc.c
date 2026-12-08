// bss: 0x021203c8-0x021203cc
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pools[2][0x400];     /* 0x000 */
    void *queues[2];        /* 0x800 */
    void *task;             /* 0x808 */
} UnkStruct_021203c8;

extern void func_0208e3e0(s32 a, void *task);
extern void func_0208d650(void *p);

UnkStruct_021203c8 *data_021203c8 = 0;

void func_0208ddbc(void) {
    func_0208e3e0(1, data_021203c8->task);
    func_0208d650(&data_021203c8);
}

#pragma thumb reset
