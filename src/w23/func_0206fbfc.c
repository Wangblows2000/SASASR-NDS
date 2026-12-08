#include <nitro/types.h>
#include <w23/slots_0206fb.h>

#pragma thumb on

extern u8 data_0210c028[];
extern u8 data_020fab24[];
extern u8 data_020fab34[];
u8 func_0206fc9c(u8 *o);
void func_020d5208(const void *src, void *dst, u32 n);

u8 func_0206fbfc(u8 *o) {
    u8 i;
    u8 k;
    W23Slot *e = (W23Slot *)(o + 0x300);
    i = func_0206fc9c(o);
    e += i;
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 4) {
        s32 n = 8;
        func_020d5208(data_0210c028, e->data, n);
        e->len = n;
        e->type = 6;
        i++;
        e++;
    }
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 7) {
        s32 n = 8;
        func_020d5208(data_020fab24, e->data, n);
        e->len = n;
        e->type = 9;
        i++;
        e++;
    }
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 8) {
        s32 n = 0xb;
        func_020d5208(data_020fab34, e->data, n);
        e->len = n;
        e->type = 0xa;
        i++;
    }
    return i;
}

#pragma thumb reset
