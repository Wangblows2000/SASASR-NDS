#include <nitro/types.h>

typedef struct {
    u8 _0[8];
    u32 initialized;  /* 0x08 */
    u32 fc;           /* 0x0c */
    u8 _10[8];
    u32 f18;          /* 0x18 */
} UnkState_020e0160;

extern UnkState_020e0160 data_0212c288;
extern u8 data_0212c380[];

void func_020dff00(void);
void func_020d87bc(void);
BOOL func_020d88b8(u32 tag, u32 flag);
void func_020d886c(u32 tag, void *cb);
void func_020e01d8(void);
void func_020e0538(void *p);
void func_020e00f8(u32 enable);
void func_020e0324(void);
void func_020e0340(void);
void func_020e03a4(void);

#pragma thumb on
void func_020e0160(void) {
    if (data_0212c288.initialized) {
        return;
    }
    data_0212c288.initialized = 1;
    func_020dff00();
    data_0212c288.fc = 0;
    func_020d87bc();
    while (!func_020d88b8(0xd, 1)) {
    }
    func_020d886c(0xd, func_020e0324);
    func_020e01d8();
    func_020d886c(0xd, NULL);
    func_020d886c(0xd, func_020e0340);
    data_0212c288.f18 = 0;
    func_020e0538(data_0212c380);
    func_020d886c(0x11, func_020e03a4);
    func_020e00f8(0);
}
#pragma thumb reset
