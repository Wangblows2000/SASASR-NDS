// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Core/Lookup2Hash.h"

#pragma optimize_for_size on
#pragma thumb on

extern "C" void Hash_Lookup2Mix(u32 *a, u32 *b, u32 *c) {
    *a -= *b; *a -= *c; *a ^= (*c >> 13);
    *b -= *c; *b -= *a; *b ^= (*a << 8);
    *c -= *a; *c -= *b; *c ^= (*b >> 13);
    *a -= *b; *a -= *c; *a ^= (*c >> 12);
    *b -= *c; *b -= *a; *b ^= (*a << 16);
    *c -= *a; *c -= *b; *c ^= (*b >> 5);
    *a -= *b; *a -= *c; *a ^= (*c >> 3);
    *b -= *c; *b -= *a; *b ^= (*a << 10);
    *c -= *a; *c -= *b; *c ^= (*b >> 15);
}

u32 Hash_Lookup2(const u8 *k, u32 length, u32 initval) {
    u32 a, b, c;
    u32 len;
    len = length;
    a = b = 0x9e3779b9;
    c = initval;
    while (len >= 12) {
        a += (k[0] + ((u32)k[1] << 8) + ((u32)k[2] << 16) + ((u32)k[3] << 24));
        b += (k[4] + ((u32)k[5] << 8) + ((u32)k[6] << 16) + ((u32)k[7] << 24));
        c += (k[8] + ((u32)k[9] << 8) + ((u32)k[10] << 16) + ((u32)k[11] << 24));
        Hash_Lookup2Mix(&a, &b, &c);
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
    Hash_Lookup2Mix(&a, &b, &c);
    return c;
}

#pragma thumb reset
#pragma optimize_for_size reset

