#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x50];
    u32 f50;
} UnkStruct_0205a6a0_sub;

typedef struct {
    u8 pad0[0x34];
    UnkStruct_0205a6a0_sub *f34;
    u8 pad38[0x7c - 0x38];
    s32 f7c;
    u8 pad80[0x165 - 0x80];
    u8 f165[0x8168 - 0x165];
    void *f8168;
    u8 f816c[0x820c - 0x816c];
    u8 f820c[4];
} UnkStruct_0205a6a0;

extern char data_02109de8[];

void *func_020c7880(void *p, u32 size);
void func_020e2a38(char *buf, const char *fmt, ...);
void func_020c7224(void *p, char *name, void *h, u32 x);
void func_020c7f68(void *h);
void func_020c8150(u32 a, void *h);
void func_020c837c(void *p);

s32 func_0205a6a0(UnkStruct_0205a6a0 *p, UnkStruct_0205a6a0_sub *s) {
    char buf[0x100];
    p->f34 = s;
    p->f8168 = func_020c7880(p->f165, 0x8000);
    func_020e2a38(buf, data_02109de8, p->f34->f50);
    func_020c7224(p->f816c, buf, p->f8168, 0);
    func_020c7f68(p->f8168);
    func_020c8150(0xf, p->f8168);
    func_020c837c(p->f820c);
    p->f7c = 8;
    return 0;
}

#pragma thumb reset
