#include <nitro/types.h>

typedef struct {
    u8 pad0[0x30];
    fx32 f30;
    void *f34;
    s32 f38;
    u8 pad3c[0xc];
    void *f48;
    u8 pad4c[4];
    char *f50;
    u8 pad54[4];
    u8 f58;
    u8 pad59;
    u8 f5a;
} UnkStruct_02059db4;

typedef struct {
    void *vtbl;
    u32 hash;
    u32 f8;
} UnkRes_02059db4;

typedef struct {
    u8 type;
    u8 pad1;
    u16 scale;
    u32 f4;
    s32 count;
} UnkHdr_02059db4;

typedef struct {
    u8 data[0xb4];
} UnkFile_02059db4;

extern u8 data_02102ddc[];
extern char data_0210998c[];
extern u8 data_0210995c[];
extern char data_02109aec[];
extern char data_02109b0c[];
extern char data_02109b44[];
extern char data_02109b84[];

u32 func_0205706c(const char *s);
void *func_020567ac(u32 size, u32 n, u32 flag);
u32 func_0205603c(const char *s);
void func_02056e54(UnkFile_02059db4 *f);
void func_02056e88(UnkFile_02059db4 *f);
s32 func_02055fc4(UnkFile_02059db4 *f, const char *name, s32 a, s32 b, u8 d);
s32 func_02056f68(UnkFile_02059db4 *f, s32 *size);
void func_02028d7c(const char *fmt, ...);
s32 func_02056f2c(UnkFile_02059db4 *f, void *buf, s32 n, s32 *got, s32 e);
void func_02056f0c(UnkFile_02059db4 *f);

#pragma thumb on
s32 func_02059db4(void *unused, UnkStruct_02059db4 *o)
{
    UnkFile_02059db4 file;
    u8 buf16[0x10];
    UnkHdr_02059db4 hdr;
    s32 size;
    u8 buf8[8];
    s32 dummy;
    s32 got;
    void *data;
    u32 i;
    UnkRes_02059db4 *res;
    s32 n;
    s32 c;

    for (i = 0; i < func_0205706c(o->f50); i++) {
        if (o->f50[i] == '\\') {
            o->f50[i] = '/';
        }
        c = o->f50[i];
        o->f50[i] = (c >= 0 && c < 0x80) ? data_02102ddc[c] : c;
    }
    res = func_020567ac(0xc, 1, 0);
    if (res != NULL) {
        res->hash = func_0205603c(data_0210998c);
        res->vtbl = data_0210995c;
        res->f8 = 0;
    }
    if (res == NULL) {
        return 1;
    }
    func_02056e54(&file);
    if (func_02055fc4(&file, o->f50, 1, 0, 0) != 0) {
        func_02056e88(&file);
        return 1;
    }
    func_02056f68(&file, &size);
    func_02028d7c(data_02109aec, o->f50, size);
    dummy = 0;
    func_02056f2c(&file, buf16, 0x10, &dummy, 0);
    func_02056f2c(&file, buf8, 8, &dummy, 0);
    func_02056f2c(&file, &hdr, 0xc, &dummy, 0);
    n = hdr.count * 4 + 1;
    data = func_020567ac(1, n, 1);
    if (data == NULL) {
        func_02028d7c(data_02109b0c);
        func_02056e88(&file);
        return 1;
    }
    got = 0;
    func_02056f2c(&file, data, n, &got, 0);
    if (got != n) {
        func_02028d7c(data_02109b44, n, got);
        func_02056e88(&file);
        return 1;
    }
    func_02056f0c(&file);
    o->f34 = data;
    o->f58 = 3;
    o->f48 = res;
    o->f38 = n;
    o->f30 = hdr.scale << 12;
    switch (hdr.type) {
    case 2:
        o->f5a = 9;
        break;
    case 0:
        o->f5a = 7;
        break;
    case 1:
        o->f5a = 8;
        break;
    }
    func_02028d7c(data_02109b84);
    func_02056e88(&file);
    return 0;
}
#pragma thumb reset
