#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x84];
    u32 f84;
} UnkStruct_0212038c;

typedef struct {
    u8 data[0x48];
} UnkFile_0208c4dc;

extern UnkStruct_0212038c *data_0212038c;
extern char data_0210e99c[];
extern void func_0208cb98(u32 v);
extern void func_020cb280(UnkFile_0208c4dc *f);
extern BOOL func_020cb61c(UnkFile_0208c4dc *f, const char *path);
extern void func_020d86f4(void);
extern u32 func_020cb628(UnkFile_0208c4dc *f);
extern BOOL func_0208c5a4(const char *a, const char *b, s32 n);
extern void *func_0208d638(u32 size, s32 align);
extern void func_020cb45c(UnkFile_0208c4dc *f, void *buf, u32 size);
extern void func_020cb3b8(UnkFile_0208c4dc *f);
extern void func_020d5974(const void *src, void *dst);
extern void func_0208d650(void *p);

void *func_0208c4dc(const char *path, u32 *outSize, s32 align) {
    void *buf;
    UnkFile_0208c4dc file;
    u32 size;
    s32 al;
    void *out;
    func_0208cb98(data_0212038c->f84);
    func_020cb280(&file);
    if (!func_020cb61c(&file, path)) {
        func_020d86f4();
    }
    size = func_020cb628(&file);
    if (outSize != NULL) {
        *outSize = size;
    }
    if (func_0208c5a4(path, data_0210e99c, 2)) {
        al = -4;
    } else {
        al = align;
    }
    buf = func_0208d638(size, al);
    func_020cb45c(&file, buf, size);
    func_020cb3b8(&file);
    if (al > 0) {
        return buf;
    }
    size = *(u32 *)buf >> 8;
    if (outSize != NULL) {
        *outSize = size;
    }
    out = func_0208d638(size, align);
    func_020d5974(buf, out);
    func_0208d650(&buf);
    return out;
}

#pragma thumb reset
