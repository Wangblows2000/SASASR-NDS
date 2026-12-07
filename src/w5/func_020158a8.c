#include <nitro/types.h>
typedef struct { u8 pad[0x1c]; u8 rank; u8 pad2[3]; } UnkStruct_020158a8_e;
extern u8 *data_027e0064;
extern u32 data_021040d4[];
typedef struct { u8 pad[0x14]; u32 score; } UnkStruct_020158a8;

#define CUR(g) ((UnkStruct_020158a8_e *)((g) + (g)[0x1484] * 0x18))

#pragma thumb on
void func_020158a8(UnkStruct_020158a8 *p, u32 add) {
    p->score += add;
    if (p->score >= 99999999) p->score = 99999999;
    if (p->score >= data_021040d4[1]) CUR(data_027e0064)->rank = 1;
    if (p->score >= data_021040d4[2]) CUR(data_027e0064)->rank = 2;
    if (p->score >= data_021040d4[3]) CUR(data_027e0064)->rank = 3;
    if (p->score >= data_021040d4[4]) CUR(data_027e0064)->rank = 4;
    if (p->score >= data_021040d4[5]) CUR(data_027e0064)->rank = 5;
    if (p->score >= data_021040d4[6]) CUR(data_027e0064)->rank = 6;
}
#pragma thumb reset
