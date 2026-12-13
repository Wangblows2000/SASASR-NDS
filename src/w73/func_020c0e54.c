// bss: 0x02124148-0x0212414c
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020fe128 {
    u32 size;
    u32 lo;
    u32 hi;
} UnkStruct_020fe128;

typedef struct UnkStruct_020fe128_Tab {
    UnkStruct_020fe128 e[4];
} UnkStruct_020fe128_Tab;

typedef struct UnkStruct_02124148 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} UnkStruct_02124148;

u32 data_02124148 = 0;
extern u32 data_0212414c;
extern u32 data_02124150;
extern const UnkStruct_020fe128_Tab data_020fe128;
u32 func_020c0b54(u32 p0, u32 p1);
void func_020c0b4c(void *mgr);
void func_020c0b80(void *mgr, void *list, u32 addr, u32 size);
void func_020c0ca4(void *mgr, void *list);

static inline void AddRegion(void *mgr, u32 addr, u32 size) {
    if (size != 0) func_020c0b80(mgr, &data_02124150, addr, size);
}

#define MGR ((UnkStruct_02124148 *)&data_02124148)

void func_020c0e54(void) {
    UnkStruct_020fe128_Tab t = data_020fe128;
    u32 half;
    u32 rem;
    u32 rest;
    u32 i;
    u32 n;
    rest = MGR->unk10;
    half = rest >> 1;
    rem = MGR->unkc - (rest + half);
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 2) {
            if (t.e[i].size != 0 && rest != 0) {
                n = t.e[i].size;
                if (n > rest) n = rest;
                t.e[i].hi += n;
                t.e[i].size -= n;
                rest -= n;
            }
        }
    }
    t.e[1].size -= half;
    for (i = 0; i < 4; i++) {
        if (t.e[i].size != 0 && rem != 0) {
            n = t.e[i].size;
            if (n > rem) n = rem;
            t.e[i].lo += n;
            t.e[i].size -= n;
            rem -= n;
        }
    }
    func_020c0b4c(&data_02124148);
    {
    void *b = &data_0212414c;
    func_020c0b4c(b);
    MGR->unk8 = func_020c0b54(MGR->unk14, MGR->unk18 >> 4);
    if (t.e[0].hi != 0) func_020c0b80(b, &data_02124150, 0, t.e[0].hi);
    }
    if (t.e[0].lo != 0) func_020c0b80(&data_02124148, &data_02124150, t.e[0].hi, t.e[0].lo);
    if (t.e[2].hi != 0) func_020c0b80(&data_0212414c, &data_02124150, 0x40000, t.e[2].hi);
    AddRegion(&data_02124148, t.e[2].hi + 0x40000, t.e[2].lo);
    if (t.e[3].lo != 0) func_020c0b80(&data_02124148, &data_02124150, 0x60000, t.e[3].lo);
    if (t.e[1].lo != 0) func_020c0b80(&data_02124148, &data_02124150, half + 0x20000, t.e[1].lo);
    func_020c0ca4(&data_02124148, &data_02124150);
    func_020c0ca4(&data_0212414c, &data_02124150);
}

#pragma thumb reset
