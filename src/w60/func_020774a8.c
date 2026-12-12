// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 mode;
    u8 pad4[0x10];
    u8 *buf;
    u8 pad18[0x14];
    u32 f2c;
} W60Ctx_020774a8;

typedef struct {
    s8 a;
    s16 b;
    s16 len;
} W60Loc_020774a8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u32 f4;
} W60Pkt_020774a8;

extern W60Ctx_020774a8 data_0211dd74;
extern char data_0210d4dc[];

void func_02077bd4(void *dst, s32 v, u32 n);
void func_02077bc4(void *dst, const void *src, u32 n);
void func_02076708(s32 code);
u16 func_02077ca0(u16 v);
u32 func_02077c78(u32 v);
void func_0207767c(s32 mode, void *out, void *src, s16 *lenp, s16 *flag, s8 *x);
s32 func_020779fc(u8 *buf, u32 n, const char *key, u32 keylen);
void func_020776d0(u8 *buf, u32 a, s32 b, s32 c, s32 d, s32 e, void *key);
void func_02077728(u8 *buf, s32 len, s32 flag, void *dst);

s32 func_020774a8(s32 unused, const u8 *src, void *dst) {
    u8 key[8];
    W60Pkt_020774a8 pkt;
    W60Loc_020774a8 s;
    u8 *buf;

    s.a = 0;
    s.len = 0;
    s.b = 0;
    buf = data_0211dd74.buf;
    func_02077bd4(&pkt, 0, 8);
    func_02077bd4(buf, 0, 0x5dc);
    pkt.f0 = 2;
    pkt.f1 = 0;
    pkt.f2 = func_02077ca0(4);
    pkt.f4 = data_0211dd74.f2c;
    pkt.f4 = func_02077c78(pkt.f4);
    s.len = 8;
    func_0207767c(data_0211dd74.mode, buf + 0x18, &pkt, &s.len, &s.b, &s.a);
    func_02077bc4(key, src + 8, 8);
    if (func_020779fc(key, 8, data_0210d4dc, 6) != 0) {
        func_02076708(2);
        return -1;
    }
    func_020776d0(buf, 0x2000, s.len, s.b, s.a, 0x11, key);
    s.len += 0x18;
    func_02077728(buf, s.len, 0, dst);
    return 0;
}

#pragma thumb reset
