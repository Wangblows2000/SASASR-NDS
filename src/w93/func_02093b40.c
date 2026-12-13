#include <nitro/types.h>

typedef struct {
    u8 idx;
    u8 b1;
    u8 pad2[2];
    u32 unk4;
} UnkRec93_02093b40;

extern char data_0210ebec[];
extern char data_0210ebf8[];
extern char data_0210ec04[];

u8 *func_020996c0(void);
void func_020ad54c(u32 sock, const char *msg, s32 n);
s32 func_020e4670(const char *s, char **end, s32 base);
s32 func_02091a54(void);
s32 func_02099bbc(void);
void func_02093f64(void);
void func_020996cc(u32 v);
void func_02093f80(s32 err, s32 code);
BOOL func_020ad544(u32 sock, u32 v);
s32 func_02099778(void);
u32 *func_02091a94(s32 idx);
UnkRec93_02093b40 *func_02091ad0(s32 idx);
void func_0209a7e0(u8 v);
void func_020ad774(u32 sock, UnkRec93_02093b40 *rec);
void func_02096960(u32 v);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define U16(o) (*(u16 *)(func_020996c0() + (o)))
#define U8(o) (*(u8 *)(func_020996c0() + (o)))
#define SWAP16(s) (u16)((((s) >> 8) & 0xff) | (((s) << 8) & 0xff00))

#pragma thumb on
void func_02093b40(u32 a0, u32 sock, u32 ip, u16 port, s32 a4, const char *s5, u32 a6)
{
    s32 idx;
    s32 n = 0;
    s32 m;
    u32 *pp;
    UnkRec93_02093b40 *rec;

    if (func_020996c0() != 0 && F32(0x61c) == 5) {
        return;
    }
    if (func_020996c0() == 0 || F32(0x61c) != 6 || U8(0x62a) != 0) {
        func_020ad54c(sock, data_0210ebec, -1);
        return;
    }
    if (s5 != 0 && a6 != 0) {
        n = func_020e4670(s5, 0, 10);
    }
    idx = func_02091a54();
    if (idx == -1) {
        func_020ad54c(sock, data_0210ebf8, -1);
        if (func_02099bbc() == 1) {
            func_02093f64();
            func_020996cc(1);
            return;
        }
        func_02093f80(6, -0x1543c);
        return;
    }
    if (ip != F32(0x564) || SWAP16(port) != U16(0x568)) {
        if (n == F32(0x554)) {
            F32(0x564) = ip;
            U16(0x568) = SWAP16(port);
        } else {
            func_020ad54c(sock, data_0210ec04, -1);
            return;
        }
    }
    *(u64 *)(func_020996c0() + 0x608) = 0;
    if (func_020ad544(sock, F32(0x8)) == 0) {
        func_02093f80(6, -0x13a1a);
        return;
    }
    func_02093f64();
    if (F32(0x5a4) == 0 && func_02099778() == 1) {
        m = a4 >> 1;
        if (m >= 0xffff) {
            m = 0xffff;
        }
        U16(0x630) = m;
    }
    pp = func_02091a94(idx);
    rec = func_02091ad0(idx);
    *pp = sock;
    rec->idx = idx;
    rec->b1 = U8(0x56a);
    rec->unk4 = F32(0x554);
    func_0209a7e0(rec->b1);
    func_020ad774(sock, rec);
    func_02096960(2);
}
#pragma thumb reset
