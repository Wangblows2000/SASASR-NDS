#include <nitro/types.h>

typedef struct {
    const char *names[8];
} NameTable_0203b304;

typedef struct {
    u8 pad0[0x14];
    u8 index;     /* 0x14 */
    u8 pad15[3];
    void *f18;    /* 0x18 */
} UnkStruct_0203b304;

extern NameTable_0203b304 data_02107c88;
extern u8 data_02118c80[];
extern char data_02107ca8[];
extern char data_02107cd8[];
extern void *data_02115164;
extern u8 data_02118c0c[];

void func_02037fe0(s32 id);
void func_02037ff8(void);
void *func_02065490(void *mgr, const char *dir, const char *name);
void func_020655c8(void *mgr, void *res);
BOOL func_02064a0c(void *p, u32 key, s32 a, s32 b);
void func_02064ba8(void *p, u32 key, s32 a);

#pragma thumb on


void func_0203b304(UnkStruct_0203b304 *p)
{
    func_02037fe0(2);
    {
        NameTable_0203b304 t = data_02107c88;
        data_02115164 = func_02065490(data_02118c80, data_02107ca8, t.names[p->index]);
    }
    func_020655c8(data_02118c80, data_02115164);
    func_02064a0c(data_02118c0c, 0xdf93125b, 1, 0);
    {
        NameTable_0203b304 t = data_02107c88;
        p->f18 = func_02065490(data_02118c80, data_02107cd8, t.names[p->index]);
    }
    func_020655c8(data_02118c80, p->f18);
    func_02064a0c(data_02118c0c, 0x39a9538d, 1, 0);
    func_02064a0c(data_02118c0c, 0x887d7512, 1, 1);
    func_02064ba8(data_02118c0c, 0x38be4a20, 1);
    func_02064ba8(data_02118c0c, 0x8aaa2149, 1);
    func_02037ff8();
}

#pragma thumb reset
