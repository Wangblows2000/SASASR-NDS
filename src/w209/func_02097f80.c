#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x15];
    u8 f15;                 /* 0x015 */
    u8 pad16[0x554 - 0x16];
    u32 f554;               /* 0x554 */
    u32 f558;               /* 0x558 */
    u32 f55c;               /* 0x55c */
    u16 f560;               /* 0x560 */
    u16 f562;               /* 0x562 */
    u8 pad564[0x56a - 0x564];
    u8 f56a;                /* 0x56a */
    u8 f56b;                /* 0x56b */
    u8 pad56c[0x5d4 - 0x56c];
    u16 f5d4;               /* 0x5d4 */
    u8 pad5d6[2];
    u32 f5d8;               /* 0x5d8 */
    u8 pad5dc[0x5e4 - 0x5dc];
    u32 f5e4;               /* 0x5e4 */
    u64 f5e8;               /* 0x5e8 */
    u64 f5f0;               /* 0x5f0 */
    u8 pad5f8[0x61c - 0x5f8];
    s32 f61c;               /* 0x61c */
    u8 pad620[0x678 - 0x620];
    u32 f678;               /* 0x678 */
    u32 f67c;               /* 0x67c */
    u8 pad680[0x770 - 0x680];
    u32 f770;               /* 0x770 */
    u32 f774;               /* 0x774 */
    u32 f778;               /* 0x778 */
    u32 f77c;               /* 0x77c */
    u8 pad780[0x7b8 - 0x780];
    u32 f7b8;               /* 0x7b8 */
    u8 f7bc[4];             /* 0x7bc */
    u32 f7c0;               /* 0x7c0 */
} Ctl_02097f80;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u16 fc;
    u16 fe;
    u8 pad10[6];
    u8 f16;
    u8 f17;
    u8 pad18[0x24 - 0x18];
    u8 f24[4];
} Info_02097f80;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} Glob_02097f80;

extern Glob_02097f80 data_021205fc;
extern char data_0210ec44[];
extern char data_0210ed44[];
extern char data_0210ed10[];

Ctl_02097f80 *func_020996c0(void);
u64 func_020d7dd8(void);
void func_0209852c(void *a);
s32 func_020b3270(void *list);
void *func_020b3264(void *list, s32 i);
BOOL func_02097c64(void *srv);
void func_020b31e4(void *list, void *srv);
u32 func_020b298c(void *srv);
u16 func_020b2990(void *srv);
u32 func_020b29c0(void *srv);
u16 func_020b29c4(void *srv);
u8 func_020b29ac(void *srv);
s32 func_020b28fc(void *srv, const char *key, s32 def);
void func_020d5174(void *dst, u32 v, u32 size);
void func_020d5208(const void *src, void *dst, u32 size);
void func_02099784(Info_02097f80 *info);
void func_020992f0(void);
u8 func_02099a40(void);
BOOL func_02098530(s32 a);
void func_02098670(void);
void func_02099ac8(void);
void func_02098fec(u32 a);
void func_02096720(u32 a);
s32 func_02096258(void);
void func_020996cc(s32 a);
void func_02096444(s32 a, s32 b, u32 c);
void func_02094c8c(s32 a, s32 b, void *c);
void func_02097e9c(void);
u32 func_02099d40(void);
void func_02092c70(u32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void *h, u32 i);

void func_02097f80(void *list, s32 state, void *arg) {
    Info_02097f80 info;
    Ctl_02097f80 *c;
    void *srv;
    s32 n;
    void *sel;
    s32 i;
    s32 best;
    s32 v;
    u32 a;
    s32 b;
    u64 t;

    data_021205fc.f14++;
    if (func_020996c0()->f5f0 != 0) {
        if ((u32)(state - 4) <= 1) {
            func_020996c0()->f5f0 = 0;
        } else {
            t = func_020d7dd8();
            func_020996c0()->f5f0 = t + 0xefb5f7;
        }
    }
    switch (state) {
    case 0:
        func_0209852c(arg);
        break;
    case 4:
        func_020996c0()->f5f0 = 0;
        for (i = 0; i < func_020b3270(list); i++) {
            arg = func_020b3264(list, i);
            if (!func_02097c64(arg)) {
                func_020b31e4(list, arg);
                i--;
            }
        }
        switch (func_020996c0()->f61c) {
        case 0x16:
            for (i = 0; i < func_020b3270(list); i++) {
                arg = func_020b3264(list, i);
                if (func_020996c0()->f5d8 != 0 && func_020996c0()->f5d8 == func_020b298c(arg) &&
                    func_020996c0()->f5d4 != 0 && func_020996c0()->f5d4 == func_020b2990(arg))
                    break;
            }
            if (i < func_020b3270(list)) {
                func_020d5174(&info, 0, sizeof(info));
                info.f0 = func_020996c0()->f678;
                info.f16 = 0xff;
                info.f4 = func_020996c0()->f5d8;
                info.fc = func_020996c0()->f5d4;
                info.f8 = func_020b29c0(arg);
                info.fe = func_020b29c4(arg);
                info.f17 = func_020b29ac(arg);
                func_020d5208(func_020996c0()->f7bc, info.f24, 4);
                if (func_020996c0()->f15 == 0) {
                    func_02099784(&info);
                    func_020992f0();
                } else if (func_020996c0()->f15 == 1) {
                    func_02099784(&info);
                    func_020992f0();
                } else if (func_020996c0()->f15 == 2) {
                    info.f16 = func_02099a40();
                    func_02099784(&info);
                    func_020992f0();
                } else if (func_020996c0()->f15 == 3) {
                    func_02099784(&info);
                    func_020992f0();
                }
            } else {
                func_020996c0()->f5e4 = 2;
                t = func_020d7dd8();
                func_020996c0()->f5e8 = t;
            }
            break;
        case 2:
            func_02098530(1);
            func_02098670();
            if (func_020b3270(list) != 0) {
                srv = func_020b3264(list, 0);
                func_02099ac8();
                func_020996c0()->f554 = func_020b28fc(srv, data_0210ec44, 0);
                func_020996c0()->f56a = 0xff;
                func_020996c0()->f558 = func_020b298c(srv);
                func_020996c0()->f560 = func_020b2990(srv);
                func_020996c0()->f55c = func_020b29c0(srv);
                func_020996c0()->f562 = func_020b29c4(srv);
                func_020996c0()->f56b = func_020b29ac(srv);
                func_02098fec(func_020996c0()->f554);
            } else {
                func_020996c0()->f5e4 = 2;
                t = func_020d7dd8();
                func_020996c0()->f5e8 = t;
                func_02099ac8();
            }
            break;
        case 4:
            while (func_020b3270(list) != 0) {
                arg = func_020b3264(list, 0);
                if (func_020b298c(arg) == func_020996c0()->f558 &&
                    func_020b2990(arg) == func_020996c0()->f560)
                    break;
                func_020b31e4(list, arg);
            }
            if (func_020b3270(list) != 0) {
                i = 0;
                v = func_020b28fc(func_020b3264(list, 0), data_0210ec44, 0);
                if (func_020996c0()->f15 == 1) {
                    func_020996c0();
                    if (v != func_020996c0()->f67c || !func_02098530(i)) {
                        func_02096720(func_020996c0()->f67c);
                        if (func_02096258() == 0) {
                            func_020996cc(3);
                            func_02099ac8();
                            func_02096444(0, 0, func_020996c0()->f67c);
                            func_02096258();
                        }
                        break;
                    }
                }
                func_020996cc(5);
                func_020b3264(list, 0);
                func_02094c8c(0, 0, &func_020996c0()->f554);
                func_02097e9c();
            } else {
                func_020996c0()->f5e4 = 2;
                t = func_020d7dd8();
                func_020996c0()->f5e8 = t;
            }
            break;
        case 0xc:
            n = func_020b3270(list);
            if (n != 0) {
                if (n > 1) {
                    best = -1;
                    for (i = 0; i < n; i++) {
                        srv = func_020b3264(list, i);
                        v = func_020b28fc(srv, data_0210ed44, -1);
                        if (best < v) {
                            sel = srv;
                            best = v;
                        }
                    }
                } else {
                    sel = func_020b3264(list, 0);
                }
                func_02099ac8();
                i = 0;
                func_020996c0()->f554 = func_020b28fc(sel, data_0210ec44, 0);
                func_020996c0()->f56a = 0xff;
                func_020996c0()->f558 = func_020b298c(sel);
                func_020996c0()->f560 = func_020b2990(sel);
                func_020996c0()->f55c = func_020b29c0(sel);
                func_020996c0()->f562 = func_020b29c4(sel);
                func_020996c0()->f56b = func_020b29ac(sel);
                func_020996c0()->f15 = func_020b28fc(sel, data_0210ed10, i - 1);
                a = func_02099d40();
                b = func_020b28fc(sel, data_0210ec44, 0);
                func_02092c70(a, b, func_020996c0()->f770, func_020996c0()->f774, func_020996c0()->f778,
                              func_020996c0()->f77c, func_020996c0()->f7b8, func_020996c0()->f7bc,
                              func_020996c0()->f7c0);
            } else {
                func_020996c0()->f5e4 = 2;
                t = func_020d7dd8();
                func_020996c0()->f5e8 = t;
            }
            break;
        }
        break;
    case 5:
        break;
    }
    data_021205fc.f14--;
}

#pragma thumb reset
