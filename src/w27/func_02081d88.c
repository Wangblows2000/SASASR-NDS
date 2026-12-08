#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    void *win;      /* 0x0c */
    u8 pad10[0x2c];
    void *task;     /* 0x3c */
    u8 pad40[0x11];
    u8 f51;         /* 0x51 */
    u8 pad52[0xa];
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;
void *func_0208d638(u32 size, u32 align);
void func_0207f15c(u32 *out, s32 a);
u8 func_02088790(UnkObj_021202f8 *obj);
void func_02081e14(void);
void func_0207cb20(void);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c818(s32 a);
void func_02081ed4(void);
void func_02081f44(void);
void *func_0208cf4c(s32 a, s32 b);
void *func_0208e360(s32 a, void (*cb)(void), s32 c, s32 d);
void func_02082620(void);
void func_02082958(void);
void func_0207f11c(void (*cb)(void));
void func_0208291c(void);
void func_0208201c(void);

void func_02081d88(void) {
    u32 val;
    data_021202f8.obj = func_0208d638(sizeof(UnkObj_021202f8), 4);
    func_0207f15c(&val, 0);
    if (val == 0) {
        data_021202f8.f0 = 0;
        data_021202f8.f2 = 0;
    }
    data_021202f8.obj->f51 = func_02088790(data_021202f8.obj);
    func_02081e14();
    func_0207cb20();
    func_0207c708(0x34, -1, 0);
    func_0207c818(2);
    func_02081ed4();
    func_02081f44();
    data_021202f8.obj->win = func_0208cf4c(0, 0);
    data_021202f8.obj->task = func_0208e360(1, func_0208291c, 0, 0x6e);
    func_02082620();
    func_02082958();
    func_0207f11c(func_0208201c);
}

#pragma thumb reset
