#include <nitro/types.h>

#pragma thumb on

#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)

typedef struct {
    char s[0x16];
} UnkName16_0208044c;

typedef struct {
    char s[0x17];
} UnkName17_0208044c;

typedef struct {
    u64 id;
    u32 x8[3];
} UnkId_0208044c;

typedef struct {
    u32 x0;
    void *x4;
} UnkStruct_021202c8;

extern UnkName16_0208044c data_020fd954;
extern UnkName17_0208044c data_020fd96c;
extern char data_0210dcf4[];
extern char data_0210dd0c[];
extern UnkStruct_021202c8 data_021202c8;

void func_0207c7f0(char *name, void (*cb)(void));
void *func_0207c7b0(char *name);
void *func_0208c4dc(void *res, s32 a, s32 b);
void func_02073dec(UnkId_0208044c *id);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d752c(const void *addr, u32 size);
void func_020cee90(void *p, s32 a, u32 size);
void func_0208c580(void *p);
void func_020cf2ec(void);
void func_020cf154(void);

void func_0208044c(void) {
    UnkName16_0208044c n1 = data_020fd954;
    UnkName17_0208044c n2 = data_020fd96c;
    UnkId_0208044c id;
    u8 *p;
    s32 i;
    u8 *src;
    u8 *dst;

    func_0207c7f0(data_0210dcf4, func_020cf2ec);
    func_0207c7f0(data_0210dd0c, func_020cf154);
    data_021202c8.x4 = func_0208c4dc(func_0207c7b0(n2.s), 0, 4);
    p = func_0208c4dc(func_0207c7b0(n1.s), 0, 4);
    func_02073dec(&id);
    if (id.id == 0) {
        src = p + 0xc0;
        dst = p + 0x40;
        for (i = 0; i < 2; i++) {
            func_020d5208(src, dst, 0x20);
            src += 0x20;
            dst += 0x20;
        }
    }
    func_020d752c(p, 0x200);
    func_020cee90(p, 0, 0x200);
    func_0208c580(p);
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & ~3) | 3);
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    REG_BG2CNT = (u16)((REG_BG2CNT & ~3) | 3);
}

#pragma thumb reset
