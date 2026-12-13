#include <nitro/types.h>

extern u8 data_0212b760[];
BOOL func_020d7188(void *q, void **out, u32 block);
void func_020d71f0(void *q, void *msg, u32 block);
void func_020d74f4(void *p, u32 size);

#pragma thumb on

u16 *func_020de124(void) {
    u16 *msg;
    if (!func_020d7188(data_0212b760, (void **)&msg, 0)) {
        return NULL;
    }
    func_020d74f4(msg, 2);
    if (!(*msg & 0x8000)) {
        func_020d71f0(data_0212b760, msg, 1);
        return NULL;
    }
    return msg;
}

#pragma thumb reset
