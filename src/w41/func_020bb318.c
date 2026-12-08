#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

u8 *func_020b9628(u32 *len);
void func_020bb1e4(u8 *p, u32 len);
void func_020ba0dc(u8 *p, u32 len);
void func_020b969c(void);

void func_020bb318(void) {
    u32 len;
    u8 *p;
    for (;;) {
        p = func_020b9628(&len);
        if (len > 0x22) {
            switch (W41_SWAP16(*(u16 *)(p + 0xc))) {
            case 0x800:
                func_020bb1e4(p + 14, len - 14);
                break;
            case 0x806:
                func_020ba0dc(p + 14, len - 14);
                break;
            }
        }
        func_020b969c();
    }
}

#pragma thumb reset
