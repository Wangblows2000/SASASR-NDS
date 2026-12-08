// cc: 2.0/sp2p3
#include <nitro/types.h>

s32 func_020d83fc(void);
void func_020d8410(s32 e);
void func_020d6d2c(void *queue);

extern u32 data_027e0000[];
extern u8 data_027e0190[];

#define IRQCHECK_W48 (*(vu32 *)((u32)data_027e0000 + 0x3ff8))

void func_020d620c(BOOL clear, u32 mask) {
    s32 e = func_020d83fc();
    if (clear) {
        IRQCHECK_W48 &= ~mask;
    }
    func_020d8410(e);
    while (!(mask & IRQCHECK_W48)) {
        func_020d6d2c(data_027e0190);
    }
}
