// bss: 0x02120300-0x02120304
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    void *oam;      /* 0x04 */
    u8 pad8[0x22];
    u8 f2a;         /* 0x2a */
} UnkObj_02120300;

UnkObj_02120300 *data_02120300 = 0;
extern u8 data_0210de6c[];
void func_0207c790(void);
void func_0208ddfc(void *p);
void func_0208d0dc(s32 a);
void func_0207c7f0(void *a, void (*cb)(void));
void func_0208d388(s32 a, s32 b);
void func_0207f15c(s32 *out, s32 *out2);
void func_0207f128(s32 a, s32 b);
void func_0207f150(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_0208d650(void **p);
void func_020cef10(void);
void func_02083ea8(void);
void func_02081d88(void);
void func_020876e8(void);

void func_02082f24(void) {
    s32 idx;
    s32 mode;
    void (*next)(void);
    func_0207c790();
    func_0208ddfc(data_02120300->oam);
    func_0208d0dc(0);
    func_0207c7f0(data_0210de6c, func_020cef10);
    func_0208d388(1, 1);
    func_0208d388(0, 0x15);
    func_0207f15c(&idx, &mode);
    if (mode == 0) {
        func_0207f128(2, 1);
        func_0207f150(0, idx);
        next = func_02083ea8;
    } else if (data_02120300->f2a == 0) {
        func_0207f128(0, 1);
        func_0207f150(1, 0);
        next = func_02081d88;
    } else {
        func_0207f128(0, 0);
        func_0207f150(0, 1);
        next = func_020876e8;
    }
    func_0207f11c(next);
    func_0208d650((void **)&data_02120300);
}

#pragma thumb reset
