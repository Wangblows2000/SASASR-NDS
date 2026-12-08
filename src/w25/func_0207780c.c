// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/rc4.h>

#pragma thumb on

extern u8 data_0211eadc[];
extern u8 data_0211eade[];

void func_02077bc4(void *dst, const void *src, u32 n);

s32 func_0207780c(const u8 *src, u8 *dst, u32 len, u8 cksum, const void *iv, const void *key, u32 keylen) {
    W25Rc4 ctx;
    u8 ck;
    ctx.s = func_02075b44(len);
    if (ctx.s == NULL) {
        func_02076708(2);
        return -1;
    }
    func_02077bc4(data_0211eadc, iv, 2);
    func_02077bc4(data_0211eade, key, keylen);
    func_02077894(&ctx, data_0211eadc, keylen + 2, len);
    func_020778f8(&ctx, dst, src, len);
    ck = func_02077964(dst, len);
    if (ck != cksum) {
        func_02076708(0x12);
        func_02075b54(ctx.s);
        return -1;
    }
    func_02075b54(ctx.s);
    return 0;
}

#pragma thumb reset
