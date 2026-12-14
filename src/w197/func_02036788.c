#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_02036788;
typedef struct { u8 pad0[4]; u8 f4; } UnkSub_02036788;
typedef struct {
    u8 pad0[0x40];
    UnkSub_02036788 *f40;
} UnkUnit_02036788;

typedef struct {
    void *vtbl;
    u8 f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    void *f10;
} UnkTask_02036788;

typedef struct {
    u8 pad0[0xc6c];
    u8 f[7];
} UnkWork_02036788;

typedef struct {
    u8 pad0[8];
    UnkWork_02036788 *f8;
    u8 padc[0x214 - 0xc];
    UnkTask_02036788 *f214;
    s32 f218;
    s32 f21c;
    s32 f220;
    s32 f224;
    u8 f228;
    u8 f229;
} UnkStruct_02036788;

extern u32 data_02114cf0;
extern UnkHash_02036788 data_02114cf4;
extern char data_021047c8[];
extern void *data_027e0060;
extern u8 data_021078c4[];
extern void *data_02115168;
extern u8 data_02118c80[];
extern char data_021078dc[];
extern u8 data_02118c0c[];
extern void *data_027e0188;

u32 func_0203b000(UnkHash_02036788 *, const char *);
UnkUnit_02036788 *func_0200f718(void *, u32);
UnkUnit_02036788 *func_0200f778(void *, UnkUnit_02036788 *);
void func_02037fe0(int);
void *func_02038328(u32);
u32 func_0203b3e8(void *);
void *func_02065490(void *, const char *, u32);
void func_020655c8(void *, void *);
BOOL func_02064a0c(void *, u32, int, int);
void func_020d86f4(void);
void func_02039b7c(void *, void *, int);
void func_02037ff8(void);

#pragma thumb on
static inline UnkHash_02036788 getHash(void) {
    if (!(data_02114cf0 & 1)) {
        data_02114cf4.v = func_0203b000(&data_02114cf4, data_021047c8);
        data_02114cf0 |= 1;
    }
    return data_02114cf4;
}

void func_02036788(UnkStruct_02036788 *o) {
    UnkUnit_02036788 *u;
    UnkTask_02036788 *t;
    u = func_0200f718(data_027e0060, getHash().v);
    while (u != NULL) {
        u->f40->f4 = 0;
        u = func_0200f778(data_027e0060, u);
    }
    func_02037fe0(1);
    t = func_02038328(sizeof(UnkTask_02036788));
    if (t != NULL) {
        t->f4 = 1;
        t->f8 = -1;
        t->fc = -1;
        t->fe = 0;
        t->ff = 1;
        t->vtbl = data_021078c4;
        t->f10 = NULL;
    }
    o->f214 = t;
    t->f10 = func_02065490(data_02118c80, data_021078dc, func_0203b3e8(data_02115168));
    func_020655c8(data_02118c80, t->f10);
    if (!func_02064a0c(data_02118c0c, 0xcf9c784e, 1, 1)) {
        func_020d86f4();
    }
    func_02039b7c(data_027e0188, t, 3);
    func_02037ff8();
    o->f8->f[0] = 0;
    o->f8->f[1] = 0;
    o->f8->f[2] = 0;
    o->f8->f[3] = 0;
    o->f8->f[4] = 0;
    o->f8->f[6] = 0;
    o->f8->f[5] = 0;
    o->f220 = 0;
    o->f218 = 0;
    o->f21c = 0;
    o->f228 = 0;
    o->f229 = 0;
    o->f224 = 0;
}
#pragma thumb reset
