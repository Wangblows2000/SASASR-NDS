#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    u8 f14;         /* 0x14 */
} UnkObj_02120304;

extern UnkObj_02120304 *data_02120304;
BOOL func_0208cc0c(s32 a);
void func_0207def4(void);
void func_02089254(s32 a);
BOOL func_02083670(s32 n);
void func_0207e120(s32 a);
void func_0207e130(s32 a);
void func_0207e140(s32 a);
void func_0207f11c(void (*cb)(void));
void func_02083484(void);

void func_02083428(void) {
    s32 z;
    if (func_0208cc0c(1)) {
        return;
    }
    z = 0;
    if (func_0208cc0c(0)) {
        return;
    }
    func_0207def4();
    func_02089254(0x14);
    if (data_02120304->f14 == 0) {
        func_0207e120(z);
        func_0207e140(z);
    } else {
        if (func_02083670(0x1a)) {
            func_0207e130(z);
        }
        func_0207e140(0);
    }
    func_0207f11c(func_02083484);
}

#pragma thumb reset
