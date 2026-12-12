#include <nitro/types.h>

#pragma thumb on

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

extern char data_0210db14[];
extern char *data_0210daf8[];
extern void *data_021202b8;
extern char data_0210db24[];
extern char data_0210db38[];
extern char data_0210db4c[];
extern char data_0210db60[];
extern char data_0210db74[];
extern char data_0210db8c[];
extern char data_0210dba4[];
extern char data_0210dbbc[];
extern char data_0210dbd4[];
extern char data_0210dbec[];
extern char data_0210dc04[];
extern char data_0210dc18[];

void func_0208893c(void);
void func_0207f1e4(void);
void func_0207c93c(void);
void func_0207ca80(void);
void func_0207c6fc(void);
s32 func_0207f178(void);
BOOL func_0207f194(s32 a);
void *func_0207f218(char *name);
void *func_0207c7b0(char *name);
void func_0208ca3c(s32 a, void *p);
void func_0207c7f0(char *name, void (*cb)(void));
s32 func_0207f184(void);
void func_0208d33c(s32 a, s32 b);
void func_0207f11c(void (*fn)(void));
void func_020cf2a8(void);
void func_020ceed0(void);
void func_020cf04c(void);
void func_020cef50(void);
void func_020cf2ec(void);
void func_020cee90(void);
void func_020cf010(void);
void func_020cef10(void);
void func_020cf110(void);
void func_0207f830(void);

void func_0207f6d4(void) {
    char *name;

    func_0208893c();
    func_0207f1e4();
    func_0207c93c();
    func_0207ca80();
    func_0207c6fc();
    if (func_0207f178() == 1 && func_0207f194(2)) {
        name = data_0210db14;
    } else {
        name = data_0210daf8[func_0207f178()];
    }
    data_021202b8 = func_0207f218(name);
    func_0208ca3c(1, func_0207c7b0(data_0210db24));
    func_0208ca3c(0, func_0207c7b0(data_0210db38));
    func_0207c7f0(data_0210db4c, func_020cf2a8);
    func_0207c7f0(data_0210db60, func_020ceed0);
    func_0207c7f0(data_0210db74, func_020cf04c);
    func_0207c7f0(data_0210db8c, func_020cef50);
    func_0207c7f0(data_0210dba4, func_020cf2ec);
    func_0207c7f0(data_0210dbbc, func_020cee90);
    func_0207c7f0(data_0210dbd4, func_020cf010);
    func_0207c7f0(data_0210dbec, func_020cef10);
    switch (func_0207f184()) {
    case 0:
        func_0207c7f0(data_0210dc04, func_020cf110);
        break;
    case 1:
        func_0207c7f0(data_0210dc18, func_020cf110);
        break;
    }
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    func_0208d33c(1, 2);
    func_0208d33c(0, 2);
    func_0207f11c(func_0207f830);
}

#pragma thumb reset
