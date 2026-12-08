#include <nitro/types.h>

extern u16 data_02129a78;
void func_020d87bc(void);
BOOL func_020d88b8(u32 tag, BOOL flag);
void func_020d886c(u32 tag, void (*cb)(u32, u32, BOOL));
void func_020d653c(u32 tag, u32 data, BOOL err);

void func_020d84b0(void) {
    if (data_02129a78) {
        return;
    }
    data_02129a78 = 1;
    func_020d87bc();
    while (!func_020d88b8(0xc, TRUE)) {
    }
    func_020d886c(0xc, func_020d653c);
}
