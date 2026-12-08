#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
    u32 unk4;
    s32 unk8;
    u8 pad[0x48];
    u32 unk54;
} UnkStruct_0210e9e4;
extern UnkStruct_0210e9e4 data_0210e9e4;
void func_0208e630(void);
void func_0208e634(void);
s32 func_0208eda8(u32, u32, u32, void *, void *, u32);
BOOL func_0208ec20(void);
void func_0208e944(void);

s32 func_0208e968(void) {
    switch (data_0210e9e4.state) {
    case 0:
        break;
    case 1:
        func_0208e944();
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        data_0210e9e4.unk8 = func_0208eda8(data_0210e9e4.unk54, 0, 0, func_0208e630, func_0208e634, 0);
        if (data_0210e9e4.unk8 >= 0) {
            data_0210e9e4.state = 5;
        } else {
            func_0208e944();
        }
        break;
    case 5:
        if (func_0208ec20() == 0) {
            func_0208e944();
        }
        break;
    case 6:
        data_0210e9e4.unk8 = func_0208eda8(data_0210e9e4.unk54, 0, 0, func_0208e630, func_0208e634, 0);
        if (data_0210e9e4.unk8 >= 0) {
            data_0210e9e4.state = 7;
        } else {
            func_0208e944();
        }
        break;
    case 7:
        if (func_0208ec20() == 0) {
            func_0208e944();
        }
        break;
    case 8:
        break;
    }
    return data_0210e9e4.state;
}

#pragma thumb reset
