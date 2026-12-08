#include <nitro/types.h>
typedef struct {
    s32 f0;
    void *f4;
    void *f8;
} UnkStruct_0211bb34;
extern UnkStruct_0211bb34 data_0211bb34;
void func_020c108c(void);
void func_020c0e54(void);
void func_020cfe80(void);
void func_020cfe70(void);
void func_020d50b8(u32 v, void *d, u32 n);
void func_020cfe90(void);
void func_020cfea0(void);
void func_02038350(void *p);
#pragma thumb on
void func_02069138(void) {
    func_020c108c();
    func_020c0e54();
    func_020cfe80();
    func_020cfe70();
    func_020d50b8(0xc0, (void *)0x07000400, 0x400);
    *(vu16 *)0x04000304 |= 0x8000;
    func_020cfe90();
    func_020cfea0();
    func_02038350(data_0211bb34.f8);
    data_0211bb34.f8 = 0;
    func_02038350(data_0211bb34.f4);
    data_0211bb34.f4 = 0;
}
#pragma thumb reset
