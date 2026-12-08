#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char name[0x19];
} UnkName_020fd9f8;

typedef struct {
    char name[0x16];
} UnkName_020fd9e0;

typedef struct {
    u16 priority : 2;
    u16 rest : 14;
} UnkBgCnt_02081e14;

typedef struct {
    u8 pad0[4];
    void *f4;
    void *f8;
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkName_020fd9f8 data_020fd9f8;
extern UnkName_020fd9e0 data_020fd9e0;
extern u8 data_0210ddf4[];
extern UnkStruct_021202f8 data_021202f8;
void func_0207c7f0(void *a, void (*cb)(void));
void *func_0207c7b0(char *name);
void *func_0208c4dc(void *p, u32 *out, u32 n);
void func_02088098(void *p);
void func_020880f8(void);
void func_020cf198(void);

void func_02081e14(void) {
    UnkName_020fd9f8 name1 = data_020fd9f8;
    UnkName_020fd9e0 name2 = data_020fd9e0;
    func_0207c7f0(data_0210ddf4, func_020cf198);
    data_021202f8.obj->f4 = func_0208c4dc(func_0207c7b0(name1.name), 0, 4);
    func_02088098(data_021202f8.obj->f4);
    func_020880f8();
    data_021202f8.obj->f8 = func_0208c4dc(func_0207c7b0(name2.name), 0, 4);
    ((UnkBgCnt_02081e14 *)0x04001008)[0].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04001008)[1].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[0].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[1].priority = 2;
    ((UnkBgCnt_02081e14 *)0x04000008)[2].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[3].priority = 2;
}

#pragma thumb reset
