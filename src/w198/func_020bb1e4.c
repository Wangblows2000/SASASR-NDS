#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

BOOL func_020b9438(u32 addr);
u32 func_020b9360(u8 *p, u32 len);
void func_020b9858(const u8 *mac, u32 ip, BOOL create);
u8 *func_020bb010(u8 *ip, BOOL *done);
void func_020baebc(u8 *ip, u8 *udp, u32 len);
void func_020ba318(u8 *ip, u8 *icmp, u32 len);
void func_020bae04(u8 *ip, u8 *tcp, u32 len);

static inline u16 sw16(u16 x) { return (u16)((x >> 8) | (x << 8)); }
static inline u32 ipa(u8 *p) { return ((u32)sw16(*(u16 *)p) << 16) | sw16(*(u16 *)(p + 2)); }

typedef struct {
    u8 pad[0x44];
    void (*free)(void *p);
} W198IpFree;

void func_020bb1e4(u8 *p, u32 len) {
    BOOL done;
    u32 hl;
    u32 tot;
    u8 proto;
    if (ipa(p + 0x10) != ipa(p + 0xc)) {
        if (len < 0x14) return;
        hl = p[0] & 0xf;
        if ((s32)hl < 5) return;
        tot = sw16(*(u16 *)(p + 2));
        if ((s32)tot < (s32)(hl * 4)) return;
        if (len < tot) return;
        if (!func_020b9438(ipa(p + 0x10))) return;
        if (func_020b9360(p, (p[0] & 0xf) * 4) != 0xffff) return;
        if (data_02121dd8.ip == ipa(p + 0x10))
            func_020b9858(p - 8, ipa(p + 0xc), 1);
    }
    p = func_020bb010(p, &done);
    if (p == 0) return;
    hl = (p[0] & 0xf) * 4;
    tot = sw16(*(u16 *)(p + 2)) - hl;
    proto = p[9];
    if (proto == 0x11) {
        func_020baebc(p, p + hl, tot);
    } else if (data_02121dd8.ip != 0) {
        if (proto == 1) func_020ba318(p, p + hl, tot);
        else if (proto == 6) func_020bae04(p, p + hl, tot);
    }
    if (done) ((W198IpFree *)&data_02121dd8)->free(p - 0xe);
}

#pragma thumb reset
