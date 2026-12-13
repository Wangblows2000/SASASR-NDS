#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_0200efec;

extern char data_02103f30[];
extern char data_02103f3c[];
extern void *data_021145cc;
extern void *data_021145c4;
extern u8 data_02114f5d;

void func_020d680c(char *, const char *, ...);
u32 func_0203b000(UnkHash_0200efec *, const char *);
BOOL func_02005f1c(void *, UnkHash_0200efec, UnkHash_0200efec);
void *func_02005bbc(void *, UnkHash_0200efec, UnkHash_0200efec);
void func_02005c60(void *, UnkHash_0200efec, UnkHash_0200efec);
void *func_020383d0(UnkHash_0200efec, const char *, void *, UnkHash_0200efec, u8, u8);
u32 func_02039498(void **arr, s32 n);
void func_020051b0(void *, void *);

#pragma thumb on


static inline UnkHash_0200efec NoneH_0200efec(void)
{
    UnkHash_0200efec t;
    t.v = -1;
    return t;
}

static inline UnkHash_0200efec MkHash_0200efec(const char *str)
{
    UnkHash_0200efec t;
    t.v = func_0203b000(&t, str);
    return t;
}

void func_0200efec(void *self, UnkHash_0200efec h, const char *name, u32 *out, u8 flag)
{
    char buf1[0x100];
    char buf2[0x100];
    void *arr[16];
    UnkHash_0200efec h1;
    UnkHash_0200efec h2;
    void *r;
    s32 n;
    s32 i;

    n = 1;
    func_020d680c(buf1, data_02103f30, name);
    h1.v = func_0203b000(&h1, buf1);
    if (func_02005f1c(data_021145cc, h, h1)) {
        data_02114f5d = 1;
        r = func_02005bbc(data_021145cc, h, h1);
        data_02114f5d = 0;
    } else {
        r = 0;
    }
    arr[0] = func_020383d0(h, name, 0, NoneH_0200efec(), 0, 0);
    if (flag) {
        for (; n < 16; n++) {
            func_020d680c(buf2, data_02103f3c, name, n);
            h2 = MkHash_0200efec(buf2);
            if (!func_02005f1c(data_021145cc, h, h2)) {
                break;
            }
            arr[n] = func_020383d0(h, buf2, r, NoneH_0200efec(), 0, 0);
        }
    }
    *out = func_02039498(arr, n);
    for (i = 0; i < n; i++) {
        if (arr[i] != 0) {
            func_020051b0(data_021145c4, arr[i]);
        }
    }
    if (r != 0) {
        func_02005c60(data_021145cc, h, h1);
    }
}

#pragma thumb reset
