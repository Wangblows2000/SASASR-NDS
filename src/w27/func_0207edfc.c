#include <nitro/types.h>
#include <w27/w27.h>

#pragma thumb on

void func_020ce360(void);
BOOL func_020d7d8c(void);
BOOL func_020d7ee4(void);
void func_020d86f4(void);
void func_020ce32c(s32 a);
void func_020ce1a0(void);
void func_020cc680(s32 a);
void func_020d9ca0(void);
void func_020d89f8(void);
void func_0208e098(void);
void func_0208d5c8(void *p);
void func_0208dc0c(void);
void func_0208e234(void);
void func_0208c2ec(void);
void func_0208d6a4(void);
void func_0208cbcc(void);
void *func_0208d638(u32 size, u32 align);
void func_02074578(void);
void func_0208d650(void **p);

void func_0207edfc(void) {
    void *buf;
    s32 z;
    u16 ime = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 0;
    func_020ce360();
    *(vu32 *)0x04001000 &= 0xfffeffff;
    if (!func_020d7d8c()) {
        func_020d86f4();
    }
    if (!func_020d7ee4()) {
        func_020d86f4();
    }
    z = 0;
    func_020ce32c(0);
    func_020ce1a0();
    func_020cc680(z - 1);
    func_020d9ca0();
    func_020d89f8();
    func_020ce360();
    *(vu32 *)0x04001000 &= 0xfffeffff;
    func_0208e098();
    func_0208d5c8(data_0212028c.f4);
    func_0208dc0c();
    func_0208e234();
    func_0208c2ec();
    func_0208d6a4();
    func_0208cbcc();
    buf = func_0208d638(0x700, 0x20);
    func_02074578();
    func_0208d650(&buf);
}

#pragma thumb reset
