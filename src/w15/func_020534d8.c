#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0xc]; } UnkBuf_020534d8;
extern u8 *data_027e0064;
extern void *data_027e018c;
u8 *func_02043154(void *p);
void func_020751f8(u8 *p);
void func_02015430(u8 *p);
void func_020753c8(u8 *p, UnkBuf_020534d8 *b);
void func_020417fc(u8 *p, UnkBuf_020534d8 *b);

void func_020534d8(void) {
    UnkBuf_020534d8 buf;
    u8 *p;
    u8 *g;
    *(u8 **)(data_027e0064 + 0x148c) = data_027e0064 + 0x26c;
    p = data_027e0064 + 0x1488;
    *(u8 **)(func_02043154(data_027e018c) + 0x468) = p;
    g = data_027e0064;
    func_020751f8(g + 0x26c);
    func_02015430(data_027e0064 + 0x26c);
    func_020753c8(g + 0x26c, &buf);
    func_020417fc(func_02043154(data_027e018c), &buf);
}

#pragma thumb reset
