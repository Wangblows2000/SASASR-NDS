#include <nitro/types.h>

typedef struct {
    u32 initialized;
    void (*cb)(void);  /* 0x04 */
    u32 f8;            /* 0x08 */
} UnkState_020e03b0;

extern UnkState_020e03b0 data_0212c468;
extern u8 data_0212c46c[];
extern u8 data_0212c480[];

BOOL func_020e04ec(void);
BOOL func_020dff48(u32 n);
void func_020d50b8(u32 v, void *dst, u32 size);
void func_020e0378(void (*cb)(void));
void func_020dab64(void *p);
void func_020e04f8(void);
void func_020e0530(void);

#pragma thumb on
BOOL func_020e03b0(void) {
    if (data_0212c468.initialized) {
        return func_020e04ec();
    }
    data_0212c468.initialized = TRUE;
    if (func_020dff48(2)) {
        func_020d50b8(0, data_0212c480, 0x4c);
        func_020e0378(func_020e04f8);
        data_0212c468.cb = func_020e0530;
        data_0212c468.f8 = 0;
        func_020dab64(data_0212c46c);
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
