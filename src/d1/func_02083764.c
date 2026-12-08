// bss: 0x02120304-0x02120308
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4;
} UnkObj_02120304;

UnkObj_02120304 *data_02120304 = 0;
extern u8 data_0210df0c[];
void func_0207c790(void);
void func_0208ddfc(void *p);
void func_0208d0dc(s32 a);
void func_0207c7f0(void *p, void (*cb)(void));
void func_020cef10(void);
void func_0208d388(s32 a, s32 b);
void func_0207f15c(s32 *out, s32 a);
void func_0207f128(s32 a, s32 b);
void func_0207f150(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_02083ea8(void);
void func_0208d650(void *p);

void func_02083764(void) {
    s32 idx;
    s32 n;
    func_0207c790();
    func_0208ddfc(data_02120304->f4);
    func_0208d0dc(0);
    func_0207c7f0(data_0210df0c, func_020cef10);
    func_0208d388(1, 1);
    func_0208d388(0, 0x15);
    func_0207f15c(&idx, 0);
    n = idx;
    if (n >= 3) {
        idx = ++n;
    }
    func_0207f128(2, 1);
    func_0207f150(0, n + 3);
    func_0207f11c(func_02083ea8);
    func_0208d650(&data_02120304);
}

#pragma thumb reset
