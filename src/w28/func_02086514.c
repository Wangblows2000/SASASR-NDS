#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
} UnkWork_0212032c;

typedef struct {
    u32 f0;
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

typedef struct {
    u8 v[0x16];
} UnkName_020fdc28;

extern UnkStruct_0212032c data_0212032c;
extern UnkName_020fdc28 data_020fdc28;
extern u8 data_0210e0c4[];
extern u8 data_0210e0d8[];
extern u8 data_0210e0f0[];
extern u8 data_0210e108[];
void func_020cef10(void);
void func_020cf2ec(void);
void func_020cee90(void);
void func_020cf154(void);
void func_0207c7f0(void *p, void (*cb)(void));
void *func_0207c7b0(void *name);
void *func_0208c4dc(void *p, s32 a, s32 b);
void func_0208d33c(s32 a, s32 b);

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

void func_02086514(void) {
    UnkName_020fdc28 name = data_020fdc28;
    func_0207c7f0(data_0210e0c4, func_020cef10);
    func_0207c7f0(data_0210e0d8, func_020cf2ec);
    func_0207c7f0(data_0210e0f0, func_020cee90);
    func_0207c7f0(data_0210e108, func_020cf154);
    data_0212032c.f4->f0 = func_0208c4dc(func_0207c7b0(&name), 0, 4);
    func_0208d33c(1, 0x10);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 3;
}

#pragma thumb reset
