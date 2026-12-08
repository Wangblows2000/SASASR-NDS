// bss: 0x02120368-0x0212036c
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xa8];
    void *fa8;
} UnkStruct_02120368;

UnkStruct_02120368 *data_02120368 = 0;
void func_0208e3c8(void *p, void *cb);
void func_0208d650(void **p);

void func_02089234(void) {
    func_0208e3c8(NULL, data_02120368->fa8);
    func_0208d650((void **)&data_02120368);
}

#pragma thumb reset
