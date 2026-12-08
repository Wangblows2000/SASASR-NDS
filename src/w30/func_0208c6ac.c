// bss: 0x02120390-0x02120394
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x220];
    u32 f220;
    u32 f224;
} UnkStruct_02120390;

extern void func_0208dcb8(u32 v);
extern void func_0208cb4c(u32 v);
extern void func_0208d650(void *p);

UnkStruct_02120390 *data_02120390 = 0;

void func_0208c6ac(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_0208dcb8(data_02120390[i].f220);
        func_0208cb4c(data_02120390[i].f224);
    }
    func_0208d650(&data_02120390);
}

#pragma thumb reset
