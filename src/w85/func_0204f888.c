#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 a;
    s32 type;
} UnkVar_0204f888;

typedef struct {
    u8 pad[8];
    s32 f8;
    u32 fc;
    u32 f10;
} UnkMsg_0204f888;

typedef struct {
    u8 pad[0x14];
    u32 f14;
} UnkPlayer_0204f888;

typedef struct {
    u8 pad[0x1330];
    u32 f1330;
    u8 pad1334[0x14];
    u32 f1348;
} UnkObj_0204f888;

typedef struct {
    void *f0;
    UnkObj_0204f888 *f4;
} UnkG_0204f888;

extern UnkG_0204f888 data_021189c0;
extern void *data_02114d7c;
extern void *data_02118478;
extern void *data_027e018c;
extern u8 data_0210afe0[];
extern char data_021084e4[];
extern char data_021086ac[];
extern char data_021086d0[];
extern char data_021086e8[];
extern char data_02108700[];
extern char data_02108718[];
extern char data_02108734[];
extern char data_02108754[];
extern char data_02108774[];
extern char data_02108794[];
extern char data_021087b0[];
extern char data_021087d0[];
u32 func_020e378c(const char *s);
u32 func_02060de8(const char *s, u32 len, u32 poly);
void func_0204ac74(void *mgr, u32 hash, UnkVar_0204f888 *v);
void func_0206c784(UnkVar_0204f888 *v);
void func_0206c770(UnkVar_0204f888 *dst, UnkVar_0204f888 *src);
void func_0206ceb4(void *self, UnkVar_0204f888 *v, s32 n);
void func_0206cf2c(void *self, UnkVar_0204f888 *v, s32 i, UnkVar_0204f888 *e);
BOOL func_0201f754(void *p, u32 id);
BOOL func_0201f7bc(void *p, u32 id);
BOOL func_0201f840(void *p, u32 id, u32 val);
void func_0201f920(void *p);
UnkPlayer_0204f888 *func_0204ac08(void *, u32, s32);
void func_02040088(u32 id, u32 mode);
void *func_02043154(void *);
u32 func_02041f94(void *);
BOOL func_02041f6c(void *, u32);
void func_02041564(void *, UnkMsg_0204f888 *);
void func_020d5208(const void *src, void *dst, u32 size);

void func_0204f888(void *unused, UnkMsg_0204f888 *msg) {
    UnkVar_0204f888 arr;
    u32 x;
    u32 y;
    UnkVar_0204f888 v1;
    UnkVar_0204f888 v6;
    UnkVar_0204f888 v7;
    UnkVar_0204f888 v11a;
    UnkVar_0204f888 v11b;
    UnkVar_0204f888 v10;
    UnkVar_0204f888 v4;
    UnkVar_0204f888 v13;
    UnkVar_0204f888 t0;
    UnkVar_0204f888 t1;
    UnkVar_0204f888 t2;
    UnkVar_0204f888 v0;
    UnkVar_0204f888 v5;
    UnkObj_0204f888 *o;
    u8 c;
    u32 i;
    BOOL found;

    o = data_021189c0.f4;
    if (o != 0) {
        switch (msg->f8) {
        case 2:
            o->f1330 = 0;
            break;
        case 3:
            break;
        case 5:
            break;
        case 13:
            o->f1348 = func_02060de8(data_021084e4, func_020e378c(data_021084e4), 0x04c11db7);
            break;
        }
    }
    switch (msg->f8) {
    case 1:
        v1.a = 0;
        v1.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_021086ac, func_020e378c(data_021086ac), 0x04c11db7), &v1);
        func_0206c784(&v1);
        return;
    case 6:
        c = *(u8 *)&msg->fc;
        func_0201f754(data_02114d7c, c);
        func_0201f840(data_02114d7c, c, func_0204ac08(data_02118478, c, 1)->f14);
        v6.a = 0;
        v6.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_021086d0, func_020e378c(data_021086d0), 0x04c11db7), &v6);
        func_0206c784(&v6);
        return;
    case 7:
        c = *(u8 *)&msg->fc;
        func_0201f754(data_02114d7c, c);
        func_0201f840(data_02114d7c, c, func_0204ac08(data_02118478, c, 1)->f14);
        v7.a = 0;
        v7.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_021086e8, func_020e378c(data_021086e8), 0x04c11db7), &v7);
        func_0206c784(&v7);
        return;
    case 11:
        func_0201f7bc(data_02114d7c, *(u8 *)&msg->fc);
        found = FALSE;
        v11a.a = 0;
        v11a.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_02108700, func_020e378c(data_02108700), 0x04c11db7), &v11a);
        func_0206c784(&v11a);
        for (i = 0; i < 4; i++) {
            if (i != func_02041f94(func_02043154(data_027e018c)) && func_02041f6c(func_02043154(data_027e018c), i)) {
                found = TRUE;
            }
        }
        if (found) {
            return;
        }
        v11b.a = 0;
        v11b.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_02108718, func_020e378c(data_02108718), 0x04c11db7), &v11b);
        func_0206c784(&v11b);
        return;
    case 10:
        func_0201f920(data_02114d7c);
        v10.a = 0;
        v10.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_02108734, func_020e378c(data_02108734), 0x04c11db7), &v10);
        func_0206c784(&v10);
        return;
    case 4:
        v4.a = 0;
        v4.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_02108754, func_020e378c(data_02108754), 0x04c11db7), &v4);
        func_0206c784(&v4);
        return;
    case 13:
        func_02040088(msg->fc, msg->f10);
        v13.a = 0;
        v13.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_02108774, func_020e378c(data_02108774), 0x04c11db7), &v13);
        func_0206c784(&v13);
        func_0201f920(data_02114d7c);
        return;
    case 15:
        arr.a = 0;
        arr.type = 0;
        x = 0;
        y = 0;
        func_020d5208(&msg->fc, &x, 4);
        func_020d5208(&msg->f10, &y, 4);
        func_0206ceb4(data_0210afe0, &arr, 2);
        t0.a = x;
        t0.type = 2;
        func_0206cf2c(data_0210afe0, &arr, 0, &t0);
        func_0206c784(&t0);
        t1.a = y;
        t1.type = 2;
        func_0206cf2c(data_0210afe0, &arr, 1, &t1);
        func_0206c784(&t1);
        func_0206c770(&t2, &arr);
        func_0204ac74(data_02118478, func_02060de8(data_02108794, func_020e378c(data_02108794), 0x04c11db7), &t2);
        func_0206c784(&t2);
        func_0201f920(data_02114d7c);
        func_0206c784(&arr);
        return;
    case 0:
        v0.a = 0;
        v0.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_021087b0, func_020e378c(data_021087b0), 0x04c11db7), &v0);
        func_0206c784(&v0);
        return;
    case 5:
        v5.a = 0;
        v5.type = 2;
        func_0204ac74(data_02118478, func_02060de8(data_021087d0, func_020e378c(data_021087d0), 0x04c11db7), &v5);
        func_0206c784(&v5);
        return;
    case 8:
        func_02041564((u8 *)func_02043154(data_027e018c) + 0x440, msg);
        return;
    }
}

#pragma thumb reset
