#include <nitro/types.h>

typedef struct {
    u8 pad0[0x24];
    u32 addr;           /* 0x24 */
} UnkPeer93_02092c70;

u8 *func_020996c0(void);
UnkPeer93_02092c70 *func_02099978(void);
void func_020947f8(u32 a, u32 b, u32 c, u32 d);
void func_020d5174(void *dst, u32 v, u32 n);
void func_02099ac8(void);
void func_02099784(UnkPeer93_02092c70 *p);
void func_020d5208(const void *src, void *dst, u32 n);
void func_02098f00(u32 a, u32 b, u32 c);
void func_020996f4(u32 v);
void func_020996cc(u32 v);
u32 func_020b300c(u32, u32, u32, u32, u32, u32, u32, void *, u32);
void func_02097f80(void);
BOOL func_02097da8(s32 v);
void func_02094480(u32 v);
BOOL func_02097d54(void);
s32 func_02092758(u32 v);
void func_020b0b84(u32 v);
s32 func_0209492c(u32 v);
void func_02096278(u32 a, u32 b);
BOOL func_02096258(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define U8(o) (*(u8 *)(func_020996c0() + (o)))

#pragma thumb on
void func_02092c70(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1, u32 s2, u32 s3, u32 s4)
{
    UnkPeer93_02092c70 saved;
    UnkPeer93_02092c70 peer;
    UnkPeer93_02092c70 tmp;
    u8 b;

    if (F32(0x798) != 0) {
        saved = *(UnkPeer93_02092c70 *)(func_020996c0() + 0x554);
        peer = *func_02099978();
        b = U8(0x62b);
    }
    func_020947f8(3, 0, a2, a3);
    F32(0x7b0) = a0;
    if (F32(0x798) == 0) {
        func_020d5174(&tmp, 0, sizeof(tmp));
        func_02099ac8();
        U8(0x56a) = 0xff;
        F32(0x554) = a1;
    } else {
        *(UnkPeer93_02092c70 *)(func_020996c0() + 0x554) = saved;
        func_02099784(&peer);
        func_020d5208(&peer.addr, func_020996c0() + 0x7bc, 4);
        U8(0x62b) = b;
    }
    F32(0x778) = s0;
    F32(0x77c) = s1;
    func_02098f00(s2, s3, s4);
    U8(0x18) = 1;
    F32(0x5dc) = F32(0x678);
    func_020996f4(1);
    if (F32(0x798) == 0) {
        func_020996cc(0x16);
    }
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = func_020b300c(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, func_02097f80, 0);
    }
    if (F32(0x5e0) == 0 && func_02097da8(5)) {
        return;
    }
    func_02094480(5);
    if (func_02097d54()) {
        return;
    }
    if (F32(0x10) == 0) {
        if (func_02092758(F32(0x678)) != 0) {
            return;
        }
    } else {
        func_020b0b84(F32(0x10));
    }
    if (F32(0x798) == 0) {
        if (func_02097da8(func_0209492c(F32(0x678)))) {
            return;
        }
    } else {
        func_020b0b84(F32(0x10));
        func_020996cc(3);
        func_02096278(a1, 0);
        if (func_02096258()) {
            return;
        }
    }
}
#pragma thumb reset
