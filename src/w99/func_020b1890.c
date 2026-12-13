#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char data[0x578];
    s32 len;
} UnkBuf_020b1890;

typedef struct {
    s32 sock;
    u8 pad4[0x80];
    s8 key[4];
    u8 pad88[0x14];
    void (*cb)(s32 type, char *data, void *arg);
    u8 pada0[8];
    s32 fa8;
    u8 padac[0xc];
    s32 fb8;
    u8 padbc[0x18];
    void (*rawcb)(char *pkt, s32 len, void *from);
    u8 padd8[0x10c - 0xd8];
    void *arg;
    u8 flags;
} UnkStruct_020b1890;

extern UnkStruct_020b1890 *data_02111b18;
extern char data_02112d6c[];
extern char data_02112d84[];
extern char data_02112dac[];
extern char data_02112de8[];
extern char data_02112e10[];
extern char data_02112e2c[];
extern char data_02112e4c[];
extern char data_02112e54[];
extern char data_02112e74[];
extern char data_02112ea4[];
extern char data_02112ec0[];
extern char data_02112ee0[];
extern char data_02112f04[];
extern char data_02112f24[];

void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void func_0209c620(s32 type, s32 cat, s32 level, const void *buf, s32 len);
s32 func_0209bdd8(s32 sock, const void *buf, s32 len, s32 flags, void *to, s32 tolen);
void func_020b0f54(UnkBuf_020b1890 *b, s32 type, void *p);
BOOL func_020b16c8(UnkStruct_020b1890 *c, UnkBuf_020b1890 *b, void *from);
BOOL func_020b180c(UnkStruct_020b1890 *c, void *from, u32 id);
void func_020b1444(UnkStruct_020b1890 *c, UnkBuf_020b1890 *b, char *data, s32 len, void *from);
s32 func_020dae88(const char *s, const char *fmt, ...);
void func_020b0fd4(UnkStruct_020b1890 *c, const char *str);
void func_020b0f74(UnkStruct_020b1890 *c, UnkBuf_020b1890 *b, char *data, s32 len);
void func_020e1294(void *dst, const void *src, u32 n);
BOOL func_020b168c(UnkStruct_020b1890 *c, u32 v);
void func_020b15c8(UnkStruct_020b1890 *c, char *buf, s32 len);

#define HTONL(x) ((u8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

void func_020b1890(UnkStruct_020b1890 *c, char *pkt, s32 len, void *from) {
    UnkBuf_020b1890 out;
    s32 id;
    s32 val;
    s32 type;
    char *data;
    char *key;
    s32 i;
    u32 v;
    char *end;

    out.len = 0;
    func_0209c578(3, 0, 0x40, data_02112d6c);
    if (c == NULL) {
        c = data_02111b18;
    }
    if (pkt[0] == ';') {
        if (c->rawcb != NULL) {
            func_0209c578(3, 0, 8, data_02112d84);
            c->rawcb(pkt, len, from);
            return;
        }
        func_0209c578(3, 0, 2, data_02112dac);
        return;
    }
    if (len < 7 || (u8)pkt[0] != 0xfe || (u8)pkt[1] != 0xfd) {
        return;
    }
    if (c->fb8 > 0) {
        c->fb8 = 0;
    }
    type = pkt[2];
    key = pkt + 3;
    data = pkt + 7;
    len -= 7;
    func_020b0f54(&out, type, key);
    switch (type) {
    case 9:
        func_0209c578(3, 0, 8, data_02112de8);
        if (func_020b16c8(c, &out, from)) {
            break;
        }
        return;
    case 0:
        func_0209c578(3, 0, 8, data_02112e10);
        if ((c->flags & 0x80) == 0x80) {
            if (len < 4) {
                return;
            }
            v = *(u32 *)data;
            data += 4;
            len -= 4;
            if (!func_020b180c(c, from, HTONL(v))) {
                return;
            }
        }
        func_020b1444(c, &out, data, len, from);
        return;
    case 1:
        func_0209c578(3, 0, 8, data_02112e2c);
        for (i = 0; i < 4; i++) {
            if (key[i] != c->key[i]) {
                return;
            }
        }
        if (len >= 15) {
            end = data + len;
            func_020dae88(end - 15, data_02112e4c, &val);
            c->flags = val;
            func_0209c578(3, 4, 8, data_02112e54, c->flags);
            if (c->fa8) {
                func_020b0fd4(c, end - 13);
            } else {
                func_0209c578(3, 0, 8, data_02112e74);
            }
        }
        func_020b0f74(c, &out, data, len);
        break;
    case 2:
        func_0209c578(3, 0, 8, data_02112ea4);
        if (len > 0x20) {
            len = 0x20;
        }
        out.data[0] = 5;
        func_020e1294(out.data + out.len, data, len);
        out.len += len;
        break;
    case 4:
        func_0209c578(3, 0, 2, data_02112ec0);
        if (c->fb8 == -1) {
            return;
        }
        for (i = 0; i < 4; i++) {
            if (key[i] != c->key[i]) {
                return;
            }
        }
        if (len < 2) {
            return;
        }
        c->fb8 = -1;
        c->cb(data[0], data + 1, c->arg);
        return;
    case 6:
        func_0209c578(3, 0, 8, data_02112ee0);
        for (id = 0; id < 4; id++) {
            if (key[id] != c->key[id]) {
                return;
            }
        }
        if (len < 4) {
            return;
        }
        out.data[0] = 7;
        __memcpy(out.data + out.len, data, 4);
        out.len += 4;
        __memcpy(&id, data, 4);
        if (!func_020b168c(c, id)) {
            func_020b15c8(c, data + 4, len - 4);
        }
        break;
    case 8:
        func_0209c578(3, 0, 0x10, data_02112f04);
        return;
    case 3:
    case 5:
    case 7:
        return;
    default:
        return;
    }
    func_0209bdd8(c->sock, out.data, out.len, 0, from, 8);
    func_0209c578(3, 0, 0x10, data_02112f24, out.len);
    func_0209c620(3, 0, 0x20, out.data, out.len);
}

#pragma thumb reset
