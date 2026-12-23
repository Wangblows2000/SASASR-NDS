#include <nitro/types.h>
#include <w32/tab61c.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u8 *unk4;
    u32 unk8;
    u32 unkC;
} UnkStruct_021205fc;

extern s32 data_0210ebdc;
extern UnkStruct_021205fc data_021205fc;
extern char data_0210ec30[];
extern char data_0210ec3c[];
extern char data_0210ec44[];
extern char data_0210ec4c[];
extern char data_0210ec74[];
extern char data_0210ec80[];

u8 *func_020996c0(void);
s32 func_0208f65c(s32);
s32 func_02094b90(char *, u32, u8, u8, u8);
s32 func_020d683c(char *, u32, const char *, ...);
void func_020b322c(u32);
s32 func_020b3160(u32, s32, s32, u8 *, s32, char *, s32);
u64 func_020d7dd8(void);

/* volatile: keeps the stacked 5th argument of func_02094b90 between the loads */
#define F64(o) (*(u64 *)(func_020996c0() + (o)))
#define F32(o) (*(volatile u32 *)(func_020996c0() + (o)))
#define F8(o) (*(volatile u8 *)(func_020996c0() + (o)))

s32 func_0209492c(u32 a0) {
    char str[0x100];
    u8 buf[0xcc];
    s32 n;
    s32 flag;
    s32 i;
    s32 ret;
    u8 mode;
    s32 len;

    n = 6;
    buf[0] = 8;
    buf[1] = 10;
    buf[2] = 0x32;
    buf[3] = 0x33;
    buf[4] = 0x34;
    buf[5] = 0x35;
    buf[6] = 0x36;
    buf[7] = 0x37;
    buf[8] = 0x38;
    flag = 1;
    n += 3;
    if (F8(0x15) == 0 || F8(0x15) == 1) {
        for (i = 0; i < 0x9a; i++) {
            u8 c = data_0212061c[i].unk0;
            if (c != 0) {
                buf[n] = c;
                n++;
            }
        }
    }
    switch ((s32)F32(0x61c)) {
    case 2:
        if (data_0210ebdc == -2) {
            mode = F8(0x7a8) == 1 ? 2 : 3;
            F8(0x7a8) = 0;
        } else if (data_0210ebdc == -1) {
            mode = F8(0x7a8) != 0 ? 2 : 0;
            F8(0x7a8) ^= 1;
        } else {
            mode = func_0208f65c(100) < data_0210ebdc ? 2 : 0;
        }
        len = func_02094b90(str, F32(0x678), F8(0x17), F8(0x15), mode);
        if (data_021205fc.unkC != 0) {
            func_020d683c(str + len, 0x100 - len, data_0210ec30, data_021205fc.unkC);
            str[0xff] = 0;
        }
        F32(0x7ac)++;
        break;
    case 3:
    case 4:
    case 0x16:
        func_020d683c(str, 0x100, data_0210ec3c, data_0210ec44, a0);
        F32(0x67c) = a0;
        break;
    case 9:
    case 10:
    case 11:
        func_020d683c(str, 0x100, data_0210ec3c, data_0210ec44, a0);
        flag = 0;
        break;
    case 12:
        func_020d683c(str, 0x100, data_0210ec4c, data_0210ec74, F32(0x790), data_0210ec80, 2,
                      data_0210ec44, F32(0x678));
        break;
    }
    func_020b322c(F32(0x5e0));
    for (i = 0; i < 1; i++) {
        ret = func_020b3160(F32(0x5e0), flag, 0, buf, n, str, 6);
        if (ret == 0 || ret != 2) {
            break;
        }
    }
    if (ret == 0) {
        u64 t = func_020d7dd8();
        F64(0x5f0) = t + 0xefb5f7;
    }
    return ret;
}

#pragma thumb reset
