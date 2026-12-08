#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f[13];
} UnkStruct_021203d0;

extern UnkStruct_021203d0 data_021203d0;
extern void *func_020cff9c(void);
extern void *func_020cffac(void);
extern void *func_020cffbc(void);
extern void *func_020cffdc(void);
extern void *func_020cfffc(void);
extern void *func_020d000c(void);
extern void *func_020d001c(void);
extern void *func_020d004c(void);
extern void *func_020d005c(void);
extern void *func_020d006c(void);
extern void *func_020d008c(void);
extern void *func_020d002c(void);
extern void *func_020d003c(void);
extern void func_020cfc3c(void *p);
extern void func_0208e1a0(void);

void func_0208e098(void) {
    data_021203d0.f[0] = func_020cff9c();
    data_021203d0.f[1] = func_020cffac();
    data_021203d0.f[2] = func_020cffbc();
    data_021203d0.f[3] = func_020cffdc();
    data_021203d0.f[4] = func_020cfffc();
    data_021203d0.f[5] = func_020d000c();
    data_021203d0.f[6] = func_020d001c();
    data_021203d0.f[7] = func_020d004c();
    data_021203d0.f[8] = func_020d005c();
    data_021203d0.f[9] = func_020d006c();
    data_021203d0.f[10] = func_020d008c();
    data_021203d0.f[11] = func_020d002c();
    data_021203d0.f[12] = func_020d003c();
    func_020cfc3c(data_021203d0.f[11]);
    func_0208e1a0();
}

#pragma thumb reset
