#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4[3];
    void *f10[3];
    u8 pad1c;
    u8 f1d;
} UnkWork_020868f0;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_020868f0 *f4;
} UnkStruct_020868f0;

typedef struct {
    u8 pad0[0xe7];
    u8 fe7;
} UnkCtx_020868f0;

extern UnkStruct_020868f0 data_0212032c;
extern UnkWork_020868f0 *data_02120330;
extern u8 data_0210e11c[];

BOOL func_0208cc0c(s32 a);
BOOL func_02089910(void);
BOOL func_0207c3e0(void);
void func_0208c7f0(void *p);
void func_0207ca58(void);
void func_0207c790(void);
void func_0208c580(void *p);
void func_0207c7f0(void *p, void (*cb)(void));
void func_020cef10(void);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f150(s32 a, s32 b);
void func_02085558(s32 a);
UnkCtx_020868f0 *func_0208897c(void);
void func_0207f8a8(void);
void func_02086d18(void);
void func_02083ea8(void);
void func_020879ec(void);

void func_020868f0(void) {
    u32 i;

    if (func_0208cc0c(1)) {
        return;
    }
    i = 0;
    if (func_0208cc0c(0)) {
        return;
    }
    if (!func_02089910()) {
        return;
    }
    if (!func_0207c3e0()) {
        return;
    }
    for (; i < 3; i++) {
        if (data_0212032c.f4->f4[i]) {
            func_0208c7f0(data_0212032c.f4->f4[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (data_0212032c.f4->f10[i]) {
            func_0208c7f0(data_0212032c.f4->f10[i]);
        }
    }
    func_0207ca58();
    func_0207c790();
    func_0208c580(data_0212032c.f4->f0);
    func_0207c7f0(data_0210e11c, func_020cef10);
    func_0208d388(1, 1);
    func_0208d388(0, 0x14);
    if (data_0212032c.f4->f1d == 2) {
        func_0207f128(0, 0);
        func_0207f11c(func_0207f8a8);
    } else {
        switch (data_0212032c.f0) {
        case 0:
        case 1:
        case 2:
            func_0207f128(2, 0);
            if (func_0208897c()->fe7 == 0xff) {
                func_0207f11c(func_02086d18);
            } else {
                func_0207f150(0, 0);
                func_02085558(0);
                func_0207f11c(func_02083ea8);
            }
            break;
        case 3:
            func_0207f128(2, 1);
            func_0207f11c(func_020879ec);
            break;
        }
    }
    func_0208d650(&data_02120330);
}

#pragma thumb reset
