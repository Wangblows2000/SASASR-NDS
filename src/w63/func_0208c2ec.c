#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0212038c {
    void *f0;           /* 0x00 */
    u8 f4[0x80];        /* 0x04 */
    void *f84;          /* 0x84 */
    u8 f88[0x5c];       /* 0x88 */
    u16 fe4;            /* 0xe4 */
} UnkStruct_0212038c;

typedef struct { u8 b[0x48]; } UnkFile_0208c2ec;
typedef struct { u8 b[0x80]; } UnkBuf_0208c2ec;
typedef struct { u32 ofs; u32 len; } UnkRange_0208c2ec;

extern UnkStruct_0212038c *data_0212038c;
extern char data_0210e974[];
extern char data_020fdecc[];
extern char data_0210e98c[];

void *func_0208d638(u32 size, u32 align);
void func_020cb280(UnkFile_0208c2ec *f);
BOOL func_020cb61c(UnkFile_0208c2ec *f, const char *path);
void func_020d86f4(void);
u16 func_020d6784(void);
u32 func_020cc480(UnkFile_0208c2ec *f);
s32 func_020cb45c(UnkFile_0208c2ec *f, void *dst, u32 len);
BOOL func_020cb3b8(UnkFile_0208c2ec *f);
void func_020cae9c(void *p);
BOOL func_020caeb0(void *p, const char *s, u32 n);
void func_020cc334(void *p, void *fn, u32 v);
BOOL func_020cc294(void *p, u32 size, u32 a0, u32 a1, u32 b0, u32 b1, void *fn1, void *fn2);
u32 func_020cc34c(void *p, void *buf, u32 size);
void *func_0208cb28(u32 a, void *p, u32 b);
void func_020d680c(UnkBuf_0208c2ec *b, const char *s1, const char *s2);
void func_020cb664(UnkBuf_0208c2ec *b);
void func_0208c458(void);
void func_0208c498(void);
void func_0208c4d8(void);

void func_0208c2ec(void) {
    UnkFile_0208c2ec file;
    UnkBuf_0208c2ec buf;
    UnkRange_0208c2ec first;
    UnkRange_0208c2ec second;
    u32 size;
    u32 n;

    data_0212038c = func_0208d638(0xe8, 4);
    func_020cb280(&file);
    if (!func_020cb61c(&file, data_0210e974)) {
        func_020d86f4();
    }
    data_0212038c->fe4 = func_020d6784();
    size = func_020cc480(&file);
    func_020cb45c(&file, &first, 8);
    func_020cb45c(&file, &second, 8);
    func_020cb3b8(&file);
    func_020cae9c(data_0212038c->f88);
    if (!func_020caeb0(data_0212038c->f88, data_020fdecc, 3)) {
        func_020d86f4();
    }
    func_020cc334(data_0212038c->f88, func_0208c458, 0x602);
    if (!func_020cc294(data_0212038c->f88, size, second.ofs, second.len, first.ofs, first.len, func_0208c498, func_0208c4d8)) {
        func_020d86f4();
    }
    n = func_020cc34c(data_0212038c->f88, 0, 0);
    data_0212038c->f0 = func_0208d638(n, 4);
    func_020cc34c(data_0212038c->f88, data_0212038c->f0, n);
    data_0212038c->f84 = func_0208cb28(0x20, data_0212038c->f4, 4);
    func_020d680c(&buf, data_0210e98c, data_020fdecc);
    func_020cb664(&buf);
}

#pragma thumb reset
