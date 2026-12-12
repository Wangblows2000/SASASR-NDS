#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct { char s[0x17]; } UnkName_020fdb74;
typedef struct { char s[0x15]; } UnkName_020fdb44;
typedef struct { char s[0x16]; } UnkName_020fdb5c;

typedef struct {
    u8 pad0[0x8];
    void *f8;
    void *fc;
    void *f10;
} UnkSub_02083fcc;

typedef struct {
    u8 pad0[0x8];
    UnkSub_02083fcc *f8;
} UnkObj_02083fcc;

extern UnkObj_02083fcc data_0212030c;
extern const UnkName_020fdb74 data_020fdb74;
extern const UnkName_020fdb44 data_020fdb44;
extern const UnkName_020fdb5c data_020fdb5c;
extern u8 data_0210df3c[];
extern u8 data_0210df50[];
extern u8 data_0210df68[];
extern u8 data_0210df80[];

void func_020cef10(void);
void func_020cf330(void);
void func_020cf2ec(void);
void func_020cee90(void);
void func_020cf198(void);
void func_0207c7f0(void *p, void (*cb)(void));
void *func_0207c7b0(void *name);
void *func_0208c4dc(void *p, s32 a, s32 b);
void func_02088098(void *p);
void func_020880f8(void);

#define REG16(a) (*(vu16 *)(a))

void func_02083fcc(void) {
    UnkName_020fdb74 n1 = data_020fdb74;
    UnkName_020fdb44 n2 = data_020fdb44;
    UnkName_020fdb5c n3 = data_020fdb5c;

    REG16(0x0400000c) = (REG16(0x0400000c) & 0x43) | 0xe18;
    func_0207c7f0(data_0210df3c, func_020cef10);
    func_0207c7f0(data_0210df50, func_020cf330);
    func_0207c7f0(data_0210df68, func_020cf2ec);
    func_0207c7f0(&n2, func_020cee90);
    func_0207c7f0(data_0210df80, func_020cf198);
    data_0212030c.f8->f8 = func_0208c4dc(func_0207c7b0(&n1), 0, 4);
    func_02088098(data_0212030c.f8->f8);
    func_020880f8();
    data_0212030c.f8->fc = func_0208c4dc(func_0207c7b0(&n2), 0, 4);
    data_0212030c.f8->f10 = func_0208c4dc(func_0207c7b0(&n3), 0, 4);
    REG16(0x04001008) = (REG16(0x04001008) & ~3) | 3;
    REG16(0x0400100a) = (REG16(0x0400100a) & ~3) | 3;
    REG16(0x04000008) = (REG16(0x04000008) & ~3) | 3;
    REG16(0x0400000a) = (REG16(0x0400000a) & ~3) | 2;
    REG16(0x0400000c) = (REG16(0x0400000c) & ~3) | 3;
    REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 2;
}

#pragma thumb reset
