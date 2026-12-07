#include <nitro/types.h>
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3[0xc - 3];
    u32 fc;
    u32 f10;
} UnkStruct_02114994;
extern UnkStruct_02114994 data_02114994;
void func_02016cec(u32);
void func_02016e30(void);
void func_02016788(void);

#pragma thumb on
void func_02016760(void) {
    for (;;) {
        while (data_02114994.b2 != 0) {
            data_02114994.b2 = 0;
            func_02016cec(data_02114994.fc);
            data_02114994.fc = data_02114994.f10;
            func_02016e30();
        }
        func_02016788();
    }
}
#pragma thumb reset
