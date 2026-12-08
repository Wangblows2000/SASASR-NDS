#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xac];
    u32 fac;
    u32 pad_b0;
    u32 fb4;
    u32 pad_b8;
    u32 fbc;
} UnkStruct_020b0b84;

extern UnkStruct_020b0b84 *data_02111b18;
extern char data_02112ae8[];
extern char data_02112b04[];
extern char data_02112b3c[];
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
u32 func_0209c198(void);
void func_020b1c98(UnkStruct_020b0b84 *c, s32 a);

void func_020b0b84(UnkStruct_020b0b84 *c) {
    func_0209c578(3, 4, 0x40, data_02112ae8);
    if (c == 0) {
        c = data_02111b18;
    }
    if (c->fbc == 0) {
        func_0209c578(3, 4, 4, data_02112b04);
        return;
    }
    if (func_0209c198() - c->fac < 10000) {
        func_0209c578(3, 4, 8, data_02112b3c);
        c->fb4 = 1;
    } else {
        func_020b1c98(c, 1);
        c->fb4 = 0;
    }
}

#pragma thumb reset
