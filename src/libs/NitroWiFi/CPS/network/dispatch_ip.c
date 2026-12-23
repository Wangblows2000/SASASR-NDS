#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

BOOL ip_isme(u32 addr);
u32 calc_checksum(u8 *p, u32 len);
void reg_arprequest(const u8 *mac, u32 ip, BOOL create);
u8 *check_frag(u8 *ip, BOOL *done);
void dispatch_udp(u8 *ip, u8 *udp, u32 len);
void dispatch_icmp(u8 *ip, u8 *icmp, u32 len);
void dispatch_tcp(u8 *ip, u8 *tcp, u32 len);

static inline u16 sw16(u16 x) { return (u16)((x >> 8) | (x << 8)); }
static inline u32 ipa(u8 *p) { return ((u32)sw16(*(u16 *)p) << 16) | sw16(*(u16 *)(p + 2)); }

typedef struct {
    u8 pad[0x44];
    void (*free)(void *p);
} W198IpFree;

void dispatch_ip(u8 *p, u32 len) {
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
        if (!ip_isme(ipa(p + 0x10))) return;
        if (calc_checksum(p, (p[0] & 0xf) * 4) != 0xffff) return;
        if (wfailed.ip == ipa(p + 0x10))
            reg_arprequest(p - 8, ipa(p + 0xc), 1);
    }
    p = check_frag(p, &done);
    if (p == 0) return;
    hl = (p[0] & 0xf) * 4;
    tot = sw16(*(u16 *)(p + 2)) - hl;
    proto = p[9];
    if (proto == 0x11) {
        dispatch_udp(p, p + hl, tot);
    } else if (wfailed.ip != 0) {
        if (proto == 1) dispatch_icmp(p, p + hl, tot);
        else if (proto == 6) dispatch_tcp(p, p + hl, tot);
    }
    if (done) ((W198IpFree *)&wfailed)->free(p - 0xe);
}

#pragma thumb reset
