#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u8 pad4[8];
    u32 fc;
    u32 f10;
    u8 *f14;
} UnkStruct_02041420;

u32 func_020d83fc(void);
void func_020d8410(u32);

void func_02041420(UnkStruct_02041420 *r) {
    u32 len = ((*(u32 *)(r->f14 + r->fc) >> 16) + 3) & ~3;
    u32 e;
    r->fc += len;
    if (r->fc >= r->f0) {
        r->fc -= r->f0;
    }
    e = func_020d83fc();
    r->f10 -= len;
    func_020d8410(e);
}

#pragma thumb reset
