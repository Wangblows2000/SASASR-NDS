#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
} UnkStruct_0210a51c;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u32 f8;
    u8 padc[0x18 - 0xc];
    void *f18;
    void *f1c;
    u32 f20;
    u8 pad24[0x78 - 0x24];
    u32 f78;
    u32 f7c;
    u8 pad80[0x8c - 0x80];
    u32 f8c;
    u32 f90;
    u8 pad94[0x8148 - 0x94];
    u32 f8148;
    u32 f814c;
    u32 f8150;
    u8 f8154;
} UnkStruct_0205eae4;

extern char data_0210a594[];
extern u8 data_0210a59c[];
extern char data_0210a5fc[];
extern UnkStruct_0210a51c data_0210a51c;
extern u8 data_0210a604[];

u32 func_0205603c(const char *s);
void func_02028d7c(const void *fmt, ...);
s32 func_0205e4bc(u32 a, const char *name, s32 c);
void *func_0205e478(void);
void *func_020567ac(u32 a, u32 b, u32 c);
void func_0205df18(void *p);
void func_0205deb4(void);

static inline BOOL check_0205eae4(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

void func_0205eae4(UnkStruct_0205eae4 *p) {
    u32 h = func_0205603c(data_0210a594);
    if (h != 0xb7a447eb) {
        func_02028d7c(data_0210a59c, 0xb7a447eb, h);
    }
    p->f4 = 0;
    p->f8 = 0;
    func_0205e4bc(8, data_0210a5fc, 0);
    p->f18 = func_0205e478();
    p->f78 = data_0210a51c.f10;
    p->f7c = data_0210a51c.f14;
    p->f1c = func_020567ac(1, 0x8000, 1);
    if (p->f1c != NULL) {
        p->f20 = 0x8000;
    }
    if (!check_0205eae4()) {
        func_0205df18(data_0210a604);
    }
    func_0205deb4();
    p->f8148 = 0;
    p->f814c = 0;
    p->f8150 = 0;
    p->f8c = 0;
    p->f90 = 0;
    p->f8154 = 0;
}

#pragma thumb reset
