#include <nitro/types.h>

#pragma thumb on

void func_020cff9c(void);
void func_020cffac(void);
void func_020d004c(void);
void func_020d005c(void);
void func_0208e1a0(void);
void func_020cf720(u32);
void func_020cf870(u32);
void func_020cf928(u32);
void func_020cf9c4(u32);
void func_020cfa30(u32);
void func_020cfb2c(u32);
void func_020cfba4(u32);
void func_020cfcac(u32);
void func_020cfd08(u32);
void func_020cfd4c(u32);
void func_020cfd9c(u32);
void func_020cfc94(u32);
extern u32 data_021203d0[];

void func_0208e0fc(void) {
    func_020cff9c();
    func_020cffac();
    func_020d004c();
    func_020d005c();
    func_0208e1a0();
    func_020cf720(data_021203d0[0]);
    func_020cf870(data_021203d0[1]);
    func_020cf928(data_021203d0[2]);
    func_020cf9c4(data_021203d0[3]);
    func_020cfa30(data_021203d0[4]);
    func_020cfb2c(data_021203d0[5]);
    func_020cfba4(data_021203d0[6]);
    func_020cfcac(data_021203d0[7]);
    func_020cfd08(data_021203d0[8]);
    func_020cfd4c(data_021203d0[9]);
    func_020cfd9c(data_021203d0[10]);
    func_020cfc94(data_021203d0[12]);
    *(vu16 *)0x04000050 = 0;
    *(vu16 *)0x04001050 = 0;
    *(vu32 *)0x04000010 = 0;
    *(vu32 *)0x04000014 = 0;
    *(vu32 *)0x04000018 = 0;
    *(vu32 *)0x0400001c = 0;
    *(vu32 *)0x04001010 = 0;
    *(vu32 *)0x04001014 = 0;
    *(vu32 *)0x04001018 = 0;
    *(vu32 *)0x0400101c = 0;
}

#pragma thumb reset
