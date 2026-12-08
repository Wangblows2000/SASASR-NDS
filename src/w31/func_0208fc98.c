#include <nitro/types.h>
#include <w31/ctx43c.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 type;
    char str[0x100];
    char str2[0x10c];
} UnkInfo_0208f754;
s32 func_0208fd44(u32);
BOOL func_020a35f0(u32, u32);
void func_020a3648(u32, u32);
void func_020a3480(u32, u32, UnkInfo_0208f754 *);

void func_0208fc98(u32 a0, u32 *a1) {
    UnkInfo_0208f754 info;
    s32 idx = func_0208fd44(a1[0]);
    if (idx == -1) {
        if (func_020a35f0(a0, a1[0])) {
            func_020a3648(a0, a1[0]);
        }
        return;
    }
    if (data_0212043c.ctx->unk34 == 0) {
        return;
    }
    func_020a3480(a0, a1[2], &info);
    ((void (*)(s32, u8, char *, u32))data_0212043c.ctx->unk34)(idx, info.type, info.str2, data_0212043c.ctx->unk38);
}

#pragma thumb reset
