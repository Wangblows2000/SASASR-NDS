#include <nitro/types.h>

typedef struct {
    s32 f0;
    u8 pad4[0x14 - 4];
    u8 f14[8];
    char f1c[0x20];
} Obj_02009300;

extern u8 data_02118c0c[];
extern char data_021034a8[];
extern char data_021034b0[];

void func_02064b84(void *, u32, s32);
void func_02064ba8(void *, u32, s32);
void func_02064ac0(void *, u32, u32, u32, s32, s32);
void func_02064c18(void *, u32, u32);
void func_02064bf8(void *, u32, void *);
const char *func_02064ca4(void *, u32, u32);
u32 func_020403d8(void);
s32 func_020403b4(void);
s32 func_020403c0(void);
void func_020d683c(char *, u32, const char *, ...);

#pragma thumb on

void func_02009300(Obj_02009300 *o)
{
    const char *s;

    func_02064b84(data_02118c0c, 0x4835d131, 1);
    func_02064ac0(data_02118c0c, 0x4835d131, 0x87ea5032, 0xd5af5591, 0, 1);
    func_02064c18(data_02118c0c, 0x9cfb0031, func_020403d8());
    func_02064bf8(data_02118c0c, 0xed65f608, o->f14);
    if (func_020403b4() > 0) {
        s = func_02064ca4(data_02118c0c, 0x81b5abbd, 0x50ca2ca7);
        func_020d683c(o->f1c, 0x20, data_021034a8, s, func_020403b4());
    } else {
        func_020d683c(o->f1c, 0x20, data_021034b0, func_02064ca4(data_02118c0c, 0x81b5abbd, 0xefd9e60d));
    }
    func_02064ba8(data_02118c0c, 0x4dc048d1, 1);
    func_02064ba8(data_02118c0c, 0x5d6fa064, 1);
    func_02064ba8(data_02118c0c, 0x84aba7e8, 1);
    func_02064ba8(data_02118c0c, 0xa1572318, 1);
    if (func_020403c0() != 7) {
        func_02064c18(data_02118c0c, 0x84aba7e8, 0xa0fa5ea4);
    }
    o->f0 = 1;
}

#pragma thumb reset
