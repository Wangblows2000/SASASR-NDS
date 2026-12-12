#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x28];
    u8 x28;
    u8 pad29;
} UnkEnt_020824cc;

typedef struct {
    UnkEnt_020824cc *x0;
    void *x4;
    void *x8;
    void *xc;
    void *x10[5];
    void *x24[5];
    u8 pad38[4];
    void *x3c;
    u8 pad40[0x12];
    u8 x52;
    u8 pad53;
    u8 x54;
} UnkStruct_020824cc;

typedef struct {
    u8 x0;
    u8 pad1[3];
    UnkStruct_020824cc *x4;
} UnkStruct_021202f8;

typedef struct {
    u8 pad0[0xf4];
    u8 xf4;
} UnkStruct_0208897c;

extern UnkStruct_021202f8 data_021202f8;
extern void *data_021202fc;

BOOL func_0208cc0c(s32 a);
BOOL func_0207c3e0(void);
void func_0208e3e0(s32 a, void *task);
void func_0208ddfc(void *obj);
void func_0208d098(void *p);
void func_0208827c(void);
void func_0207ca58(void);
void func_0207c790(void);
void func_020880d8(void);
void func_0208c580(void *p);
void func_0208d388(s32 a, s32 b);
void func_02088654(void);
UnkStruct_0208897c *func_0208897c(void);
void func_02088c80(u8 a);
void func_0207f128(s32 a, s32 b);
void func_0207f150(s32 a, s32 b);
void func_020889b4(UnkEnt_020824cc *e);
void func_0207f11c(void (*fn)(void));
void func_0208d650(void *p);
void func_02086d18(void);
void func_02086160(void);
void func_02082b54(void);
void func_020876e8(void);

void func_020824cc(void) {
    s32 i;

    if (func_0208cc0c(1) || func_0208cc0c(0) || !func_0207c3e0()) {
        return;
    }
    func_0208e3e0(1, data_021202f8.x4->x3c);
    for (i = 0; i < 5; i++) {
        if (data_021202f8.x4->x10[i] != NULL) {
            func_0208ddfc(data_021202f8.x4->x10[i]);
        }
        if (data_021202f8.x4->x24[i] != NULL) {
            func_0208ddfc(data_021202f8.x4->x24[i]);
        }
    }
    func_0208d098(data_021202f8.x4->xc);
    func_0208827c();
    func_0207ca58();
    func_0207c790();
    func_020880d8();
    func_0208c580(data_021202f8.x4->x4);
    func_0208c580(data_021202f8.x4->x8);
    func_0208d388(1, 1);
    func_0208d388(0, 0x1d);
    *(vu32 *)0x04000010 = 0;
    *(vu32 *)0x04000018 = 0;
    if (data_021202f8.x4->x54 == 0) {
        func_02088654();
        func_02088c80(func_0208897c()->xf4);
        func_0207f128(2, 0);
        func_0207f11c(func_02086d18);
    } else if (data_021202f8.x0 == 4) {
        func_02088654();
        func_0207f128(0, 1);
        func_0207f11c(func_02086160);
    } else {
        func_020889b4(&data_021202f8.x4->x0[data_021202f8.x4->x52]);
        func_0207f128(0, 0);
        if (data_021202f8.x4->x0[data_021202f8.x4->x52].x28 != 0) {
            func_0207f128(0, 1);
            func_0207f150(1, 1);
            func_0207f11c(func_02082b54);
        } else {
            func_0207f128(0, 1);
            func_0207f150(0, 1);
            func_0207f11c(func_020876e8);
        }
    }
    func_0208d650(&data_021202fc);
}

#pragma thumb reset
