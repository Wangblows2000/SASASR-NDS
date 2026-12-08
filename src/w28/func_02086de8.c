#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkStruct_02120334;

typedef struct {
    u8 v[0x16];
} UnkName_020fdc6c;

extern UnkStruct_02120334 data_02120334;
extern UnkName_020fdc6c data_020fdc6c;
extern u8 data_0210e134[];
extern u8 data_0210e14c[];
extern u8 data_0210e164[];
void func_020cf2ec(void);
void func_020cee90(void);
void func_020cf154(void);
void func_0207c7f0(void *p, void (*cb)(void));
void *func_0207c7b0(void *name);
void *func_0208c4dc(void *p, s32 a, s32 b);

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

void func_02086de8(void) {
    UnkName_020fdc6c name = data_020fdc6c;
    func_0207c7f0(data_0210e134, func_020cf2ec);
    func_0207c7f0(data_0210e14c, func_020cee90);
    func_0207c7f0(data_0210e164, func_020cf154);
    data_02120334.f4 = func_0208c4dc(func_0207c7b0(&name), 0, 4);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 3;
}

#pragma thumb reset
