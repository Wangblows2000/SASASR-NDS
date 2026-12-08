#include <nitro/types.h>
typedef struct {
    s32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} UnkStruct_0211bb34;
extern UnkStruct_0211bb34 data_0211bb34;
extern u32 data_0210af7c;
void func_020c6050(void);
#pragma thumb on
void func_0206918c(void) {
    data_0211bb34.f10 = 0;
    data_0211bb34.fc = 0;
    data_0210af7c = 0;
    func_020c6050();
    *(vu32 *)0x04000440 = 2;
    *(vu32 *)0x04000454 = 0;
    {
        s32 z = data_0211bb34.f0;
        *(vs32 *)0x04000470 = 0;
        *(vs32 *)0x04000470 = 0;
        *(vs32 *)0x04000470 = z;
    }
}
#pragma thumb reset
