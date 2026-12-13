#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char data[0x578];
    s32 len;
} UnkBuf_020b1c98;

typedef struct {
    s32 sock;
    char f4[0x80];
    u8 f84[0x24];
    s32 fa8;
    u32 fac;
    u32 fb0;
    u32 fb4;
    u8 padb8[8];
    s32 fc0;
    u8 padc4[4];
    s32 fc8;
    u8 fcc[0x104 - 0xcc];
    s32 f104;
    u16 f108;
} UnkStruct_020b1c98;

extern s32 data_02121a10;
extern void *data_02121a14[];
extern char data_02112f68[];
extern char data_02112f74[];
extern char data_02112f80[];
extern char data_02112f88[];
extern char data_02112f8c[];
extern char data_02112f90[];
extern char data_02112fa0[];
extern char data_02112fac[];
extern char data_02112fb8[];
extern char data_02112fc4[];

void func_020b0f54(UnkBuf_020b1c98 *b, s32 type, void *p);
void func_020b0cc8(UnkBuf_020b1c98 *b, const char *s);
void func_020b0ca4(UnkBuf_020b1c98 *b, s32 v);
const char *func_020b8e1c(void *p);
s32 func_020d680c(char *dst, const char *fmt, ...);
void func_020e1294(void *dst, const void *src, u32 n);
void func_020b1204(void *a, void *b, s32 c0, s32 d0, s32 c1, s32 d1, s32 c2, s32 d2);
s32 func_0209bdd8(s32 sock, const void *buf, s32 len, s32 flags, void *to, s32 tolen);
u32 func_0209c198(void);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void func_0209c620(s32 type, s32 cat, s32 level, const void *buf, s32 len);

void func_020b1c98(UnkStruct_020b1c98 *c, s32 arg) {
    UnkBuf_020b1c98 buf;
    UnkBuf_020b1c98 tmpbuf;
    char num[0x14];
    s32 i;
    u32 t;

    buf.len = 0;
    func_020b0f54(&buf, 3, c->f84);
    for (i = 0; i < data_02121a10; i++) {
        func_020d680c(num, data_02112f68, i);
        func_020b0cc8(&buf, num);
        func_020b0cc8(&buf, func_020b8e1c(data_02121a14[i]));
    }
    func_020b0cc8(&buf, data_02112f74);
    func_020b0ca4(&buf, c->fc0);
    func_020b0cc8(&buf, data_02112f80);
    func_020b0cc8(&buf, c->fc8 ? data_02112f88 : data_02112f8c);
    if (arg) {
        func_020b0cc8(&buf, data_02112f90);
        func_020b0ca4(&buf, arg);
    }
    func_020b0cc8(&buf, data_02112fa0);
    func_020b0cc8(&buf, c->f4);
    if (c->fa8) {
        func_020b0cc8(&buf, data_02112fac);
        func_020b0ca4(&buf, c->f104);
        func_020b0cc8(&buf, data_02112fb8);
        func_020b0ca4(&buf, c->f108);
    }
    if (arg != 2) {
        func_020e1294(tmpbuf.data, buf.data, buf.len);
        tmpbuf.len = buf.len;
        func_020b1204(c, tmpbuf.data, 0xff, 0, 0xff, 0, 0xff, 0);
        if (0x578 - tmpbuf.len < 1) {
            tmpbuf.len = buf.len;
            func_020b1204(c, tmpbuf.data, 0xff, 0, 0, 0, 0, 0);
        }
        func_020e1294(buf.data, tmpbuf.data, tmpbuf.len);
        buf.len = tmpbuf.len;
    } else if (0x578 - buf.len >= 1) {
        buf.data[buf.len++] = 0;
    }
    func_0209bdd8(c->sock, buf.data, buf.len, 0, c->fcc, 8);
    t = func_0209c198();
    c->fac = t;
    c->fb0 = t;
    if (arg) {
        c->fb4 = 0;
    }
    func_0209c578(3, 0, 0x10, data_02112fc4, buf.len);
    func_0209c620(3, 0, 0x20, buf.data, buf.len);
}

#pragma thumb reset
