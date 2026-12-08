// bss: 0x02120278-0x0212027c
#include <nitro/types.h>

#pragma thumb on

typedef struct { void *oam; void *task; u8 x8; } UnkStruct_02120278;
UnkStruct_02120278 *data_02120278 = 0;
void func_0208e3e0(int a, void *b);
void func_0208ddfc(void *a);
void func_0208d650(void **pp);

void func_0207cbe4(void) {
    if (data_02120278 != NULL) {
        func_0208e3e0(0, data_02120278->task);
        func_0208ddfc(data_02120278->oam);
        func_0208d650((void **)&data_02120278);
    }
}

#pragma thumb reset
