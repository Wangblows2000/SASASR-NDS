#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} UnkAddr_020b004c;

typedef struct {
    s32 sock;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 pad10[0x14];
    s32 f24;
    s32 f28;
    u8 pad2c[4];
    u32 f30;
    u16 f34;
    u8 f36;
    u8 f37;
    s32 f38;
    s32 f3c;
    s32 f40;
    s32 f44;
} UnkStruct_020b004c;

extern s32 data_02120e60;
extern char data_02111990[];

BOOL func_020affe8(void);
UnkStruct_020b004c *func_020af928(void);
s32 func_0209bd00(s32 a, s32 b, s32 c);
void func_020af978(UnkStruct_020b004c *c);
void func_020afbdc(UnkStruct_020b004c *c);
s32 func_0209be18(s32 sock, UnkAddr_020b004c *sa, s32 *len);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);

#define NTOHS(x) ((u16)((u8)((x) >> 8) | (((x) << 8) & 0xff00)))

s32 func_020b004c(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    UnkAddr_020b004c sa;
    s32 len;
    UnkStruct_020b004c *c;

    if (data_02120e60 != 1) {
        return 2;
    }
    if (!func_020affe8()) {
        return 3;
    }
    c = func_020af928();
    if (c == NULL) {
        return 1;
    }
    c->f4 = a0;
    c->fc = a2;
    c->f8 = a1;
    c->f38 = a3;
    c->f3c = a4;
    c->f40 = a5;
    c->sock = func_0209bd00(2, 2, 0);
    c->f24 = 0;
    c->f36 = 0;
    c->f37 = 0;
    c->f30 = 0;
    c->f34 = 0;
    c->f28 = 0;
    c->f44 = 5;
    if (c->sock == -1) {
        func_020af978(c);
        return 2;
    }
    func_020afbdc(c);
    len = 8;
    func_0209be18(c->sock, &sa, &len);
    func_0209c578(7, 0, 8, data_02111990, NTOHS(sa.port));
    return 0;
}

#pragma thumb reset
