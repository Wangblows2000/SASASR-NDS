// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x14];
    u8 *buf;
} W60Ctx_02077364;

typedef struct {
    s8 a;
    s16 b;
    s16 len;
    u8 key[8];
} W60Loc_02077364;

typedef struct {
    u8 f0;
    u8 pad1;
    u16 f2;
} W60Pkt_02077364;

extern W60Ctx_02077364 data_0211dd74;
extern u8 data_0211ead4[];
extern char data_0210d4dc[];

void func_02077bd4(void *dst, s32 v, u32 n);
void func_02077bc4(void *dst, const void *src, u32 n);
void *func_02075b44(u32 size);
void func_02075b54(void *p);
void func_02076708(s32 code);
s16 func_020775f0(void *p);
u16 func_02077ca0(u16 v);
void func_0207767c(s32 mode, void *out, void *src, s16 *lenp, s16 *flag, s8 *x);
s32 func_020779fc(u8 *buf, u32 n, const char *key, u32 keylen);
void func_020776d0(u8 *buf, u32 a, s32 b, s32 c, s32 d, s32 e, void *key);
void func_02077728(u8 *buf, s32 len, s32 flag, void *dst);

s32 func_02077364(s32 unused, const void *src, void *dst) {
    W60Loc_02077364 s;
    u8 *buf;
    W60Pkt_02077364 *pkt;
    u8 *out;

    s.a = 0;
    s.len = 0;
    s.b = 0;
    buf = data_0211dd74.buf;
    func_02077bd4(buf, 0, 0x5dc);
    pkt = func_02075b44(0x210);
    if (pkt == NULL) {
        func_02076708(2);
        return -1;
    }
    func_02077bd4(pkt, 0, 0x210);
    out = buf + 0x18;
    func_02077bc4(data_0211ead4, src, 8);
    func_02077bc4(s.key, data_0211ead4, 8);
    s.len = func_020775f0((u8 *)pkt + 4);
    if (s.len < 0) {
        func_02076708(3);
        if (pkt != NULL) {
            func_02075b54(pkt);
        }
        return -1;
    }
    pkt->f0 = 0;
    pkt->f2 = func_02077ca0(s.len);
    s.len += 4;
    func_0207767c(0, out, pkt, &s.len, &s.b, &s.a);
    s.b |= 0x10;
    if (func_020779fc(s.key, 8, data_0210d4dc, 6) != 0) {
        func_02076708(2);
        if (pkt != NULL) {
            func_02075b54(pkt);
        }
        return -1;
    }
    func_020776d0(buf, 0x1000, s.len, s.b, s.a, 0x11, s.key);
    s.len += 0x18;
    func_02077728(buf, s.len, 0xff, dst);
    if (pkt != NULL) {
        func_02075b54(pkt);
    }
    return 0;
}
#pragma thumb reset
