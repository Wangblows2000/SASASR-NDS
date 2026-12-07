// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021145c8[];
void func_020cc680(u32 a);
u32 func_020cc648(void *buf, u32 size);
void *func_02038338(u32 size);

static inline u16 EnableIrq(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    return prev;
}

static inline BOOL IsMode2(void) {
    BOOL r = TRUE;
    if (*(u16 *)0x02fffc40 != 2) {
        r = FALSE;
    }
    return r;
}

void func_02005280(void) {
    u32 size;

    if (data_021145c8[0]) {
        return;
    }
    data_021145c8[0] = 1;
    data_021145c8[1] = IsMode2() ? 1 : 0;
    (void)EnableIrq();
    func_020cc680(2);
    if (!IsMode2()) {
        size = func_020cc648(NULL, 0);
        func_020cc648(func_02038338(size), size);
    }
}

#pragma thumb reset
