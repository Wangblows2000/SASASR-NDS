// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/rc4.h>

#pragma thumb on

extern u8 data_0211eadc[];
extern u8 data_0211eade[];

u16 func_02077d0c(void);
void func_02077bc4(void *dst, const void *src, u32 n);

s32 func_02077790(const u8 *src, u8 *dst, u32 len, u8 *cksum, void *ivout, const void *key, u32 keylen) {
    W25Rc4 ctx;
    u16 iv;
    *cksum = func_02077964(src, len);
    ctx.s = func_02075b44(len);
    if (ctx.s == NULL) {
        return -1;
    }
    iv = func_02077d0c();
    func_02077bc4(ivout, &iv, 2);
    func_02077bc4(data_0211eadc, ivout, 2);
    func_02077bc4(data_0211eade, key, keylen);
    func_02077894(&ctx, data_0211eadc, keylen + 2, len);
    func_020778f8(&ctx, dst, src, len);
    func_02075b54(ctx.s);
    return 0;
}

#pragma thumb reset
