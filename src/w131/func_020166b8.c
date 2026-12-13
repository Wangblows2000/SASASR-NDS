#include <nitro/types.h>
typedef struct { u8 a : 4; u8 b : 4; u8 c : 4; u8 d : 4; } UnkStruct_Nib;
typedef struct {
    u8 pad0[0x5c];
    UnkStruct_Nib n;
    u8 pad5e[0x70 - 0x5e];
} UnkStruct_020166b8_info;
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3[0x10 - 3];
    u32 f10;
} UnkStruct_02114994;
extern UnkStruct_02114994 data_02114994;
extern void *data_021151ec;
extern void *data_027e0064;
extern void *data_027e018c;
void func_02016910(int);
void func_0203c900(void *, int);
void func_0203c904(void *, int);
BOOL func_02015b10(void *);
BOOL func_02015c30(void *);
void *func_02042fb4(void *);
void func_020456b8(void *, u32 *, UnkStruct_020166b8_info *, u32 *, u8 *, u8 *);
void func_020186a8(int, int, int, int);

static inline BOOL IsMode2(void) {
    return (*(vu16 *)0x02fffc40 == 2) ? TRUE : FALSE;
}

#pragma thumb on
void func_020166b8(void) {
    UnkStruct_020166b8_info info;
    u32 c;
    u32 b;
    u8 d[2];
    if (!IsMode2()) {
        func_02016910(0);
        func_0203c900(data_021151ec, 1);
        func_0203c904(data_021151ec, 1);
        if (func_02015b10(data_027e0064)) {
            func_02015c30(data_027e0064);
        }
        data_02114994.f10 = 2;
        data_02114994.b2 = 1;
    } else {
        func_02016910(1);
        void *h = func_02042fb4(data_027e018c);
        u8 *raw = (u8 *)&info;
        UnkStruct_Nib *n;
        func_020456b8(h, &b, &info, &c, &d[0], &d[1]);
        n = (UnkStruct_Nib *)(raw + 0x5c);
        func_020186a8(n->a, n->b, n->c, n->d);
    }
}
#pragma thumb reset
