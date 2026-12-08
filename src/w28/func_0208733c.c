#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf4];
    u8 ff4;
} UnkStruct_0208897c;

typedef struct {
    u8 pad0[0xa];
    u8 fa;
    u8 padb[0x14 - 0xb];
} UnkParam_020fdd04;

extern UnkParam_020fdd04 data_020fdd04;
UnkStruct_0208897c *func_0208897c(void);
void func_020d5088(const void *src, void *dst, u32 n);
void func_0207f15c(s32 *a, s32 *b);
BOOL func_0206ece4(UnkParam_020fdd04 *p);
void func_020d86f4(void);
void func_0206f078(u8 a, UnkStruct_0208897c *s);
void func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_020874dc(void);

void func_0208733c(void) {
    UnkParam_020fdd04 prm;
    s32 v;
    UnkStruct_0208897c *s = func_0208897c();
    func_020d5088(&data_020fdd04, &prm, sizeof(prm));
    func_0207f15c(NULL, &v);
    if (v == 2) {
        prm.fa = 4;
    } else {
        prm.fa = s->ff4 + 1;
    }
    if (!func_0206ece4(&prm)) {
        func_020d86f4();
    }
    if (v == 0) {
        func_0206f078(s->ff4, s);
    }
    func_0208e360(0, func_020874dc, 0, 0x78);
}

#pragma thumb reset
