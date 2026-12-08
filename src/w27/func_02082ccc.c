#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x29];
    u8 f29;
} UnkObj_02120300;

extern UnkObj_02120300 *data_02120300;
BOOL func_0208cc0c(s32 a);
void func_0207cc84(void);
void func_02089254(s32 a);
void func_0207cf18(s32 a);
void func_0207cf2c(s32 a);
void func_0207f11c(void (*cb)(void));
void func_02082d24(void);

void func_02082ccc(void) {
    if (func_0208cc0c(1)) {
        return;
    }
    if (func_0208cc0c(0)) {
        return;
    }
    func_0207cc84();
    func_02089254(0x14);
    if (data_02120300->f29 == 0) {
        func_0207cf18(0);
    }
    if (data_02120300->f29 == 0x20) {
        func_0207cf2c(0);
    }
    func_0207f11c(func_02082d24);
}

#pragma thumb reset
