#include <nitro/types.h>

typedef struct {
    u16 init;
    u16 pad2;
    u32 busy;
    u32 x8;
    u32 xc;
    u32 x10;
    u32 x14;
    u32 x18;
    u32 x1c;
    u32 x20;
} UnkStruct_02129b20;

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);
extern UnkStruct_02129b20 data_02129b20;
void func_020d87bc(void);
BOOL func_020d88b8(u32 tag, u32 proc);
void func_020d886c(u32 tag, PxiCb cb);
void func_020d8b88(u32 tag, u32 data, BOOL err);

#pragma thumb on
void func_020d89f8(void) {
    if (data_02129b20.init == 0) {
        data_02129b20.init = 1;
        data_02129b20.busy = 0;
        data_02129b20.x8 = 0;
        data_02129b20.x20 = 0;
        data_02129b20.xc = 0;
        data_02129b20.x10 = 0;
        func_020d87bc();
        while (!func_020d88b8(5, 1)) {
        }
        func_020d886c(5, func_020d8b88);
    }
}
#pragma thumb reset
