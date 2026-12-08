#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char name[0x16];
} UnkName_020fd904;

typedef struct {
    u16 priority : 2;
    u16 rest : 14;
} UnkBgCnt_0207f900;

typedef struct {
    u8 f0;
    u8 pad[3];
    void *data;
} UnkStruct_021202bc;

extern UnkName_020fd904 data_020fd904;
extern u8 data_0210dc2c[];
extern u8 data_0210dc44[];
extern u8 data_0210dc5c[];
extern UnkStruct_021202bc data_021202bc;
void func_0207c7f0(void *a, void (*cb)(void));
void *func_0207c7b0(char *name);
void *func_0208c4dc(void *p, u32 *out, u32 n);
void func_020cf2ec(void);
void func_020cee90(void);
void func_020cf154(void);

void func_0207f900(void) {
    UnkName_020fd904 name = data_020fd904;
    func_0207c7f0(data_0210dc2c, func_020cf2ec);
    func_0207c7f0(data_0210dc44, func_020cee90);
    func_0207c7f0(data_0210dc5c, func_020cf154);
    data_021202bc.data = func_0208c4dc(func_0207c7b0(name.name), 0, 4);
    ((UnkBgCnt_0207f900 *)0x04001008)[0].priority = 3;
    ((UnkBgCnt_0207f900 *)0x04001008)[1].priority = 3;
    ((UnkBgCnt_0207f900 *)0x0400000a)[0].priority = 3;
    ((UnkBgCnt_0207f900 *)0x0400000a)[1].priority = 3;
}

#pragma thumb reset
