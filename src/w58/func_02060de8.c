// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

#pragma thumb on


void func_02060d1c(u32 *a, u32 *b, u32 *c);

u32 func_02060de8(const u8 *k, u32 length, u32 initval) {
    u32 a, b, c;
    u32 len;
    len = length;
    a = b = 0x9e3779b9;
    c = initval;
    while (len >= 12) {
        a += (k[0] + ((u32)k[1] << 8) + ((u32)k[2] << 16) + ((u32)k[3] << 24));
        b += (k[4] + ((u32)k[5] << 8) + ((u32)k[6] << 16) + ((u32)k[7] << 24));
        c += (k[8] + ((u32)k[9] << 8) + ((u32)k[10] << 16) + ((u32)k[11] << 24));
        func_02060d1c(&a, &b, &c);
        k += 12;
        len -= 12;
    }
    c += length;
    switch (len) {
    case 11: c += ((u32)k[10] << 24);
    case 10: c += ((u32)k[9] << 16);
    case 9: c += ((u32)k[8] << 8);
    case 8: b += ((u32)k[7] << 24);
    case 7: b += ((u32)k[6] << 16);
    case 6: b += ((u32)k[5] << 8);
    case 5: b += k[4];
    case 4: a += ((u32)k[3] << 24);
    case 3: a += ((u32)k[2] << 16);
    case 2: a += ((u32)k[1] << 8);
    case 1: a += k[0];
    }
    func_02060d1c(&a, &b, &c);
    return c;
}

#pragma thumb reset
