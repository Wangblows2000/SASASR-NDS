#include <nitro/types.h>

typedef struct {
    u8 pad0[8];
    char *f8;
} UnkOut_02050260;

typedef struct {
    UnkOut_02050260 *f0;
    u32 f4;
} UnkArgs_02050260;

typedef struct {
    u8 pad0[0xc];
    UnkArgs_02050260 *fc;
} UnkReq_02050260;

extern void *data_027e018c;
extern char data_021087f0[];
void *func_02043154(void *);
BOOL func_02041f6c(void *, u32);
u16 *func_020417f0(void *, u32);
char *func_0204f394(u16 *);
void func_020d5208(const void *, void *, u32);
char *func_020d680c(char *, const char *);

#pragma thumb on
void func_02050260(void *unused, UnkReq_02050260 *o)
{
    UnkOut_02050260 *out = o->fc->f0;
    if (func_02041f6c(func_02043154(data_027e018c), (*(UnkArgs_02050260 **)((u8 *)o + 0xc))->f4)) {
        u16 *name = func_020417f0(func_02043154(data_027e018c), (*(UnkArgs_02050260 **)((u8 *)o + 0xc))->f4);
        if (*name != 0) {
            func_020d5208(func_0204f394(name), out->f8, 0xc);
            return;
        }
        func_020d680c(out->f8, data_021087f0);
        return;
    }
    func_020d680c(out->f8, data_021087f0);
}
#pragma thumb reset
