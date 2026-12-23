#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 ip;
    u8 mac[6];
    u16 time;
} W68Arp;

typedef struct {
    u8 pad0[0x50];
    u32 myip;
} W68NetSt;

extern W68NetSt wfailed;
extern W68Arp arpcache[8];

BOOL ip_islocal(u32 ip);
BOOL is_multicast(u32 ip);
u64 OS_GetTick(void);
void MI_CpuCopy(const void *src, void *dst, u32 n);

void reg_arprequest(const u8 *mac, u32 ip, BOOL create) {
    u16 now;
    u32 i;
    u32 idx;
    u16 best;
    if (ip == 0x7f000001 || ip == wfailed.myip) {
        return;
    }
    if (!ip_islocal(ip)) {
        return;
    }
    if (is_multicast(ip)) {
        return;
    }
    now = (u16)(OS_GetTick() >> 16);
    for (i = 0; i < 8; i++) {
        if (arpcache[i].ip == ip) {
            arpcache[i].time = now;
            MI_CpuCopy(mac, arpcache[i].mac, 6);
            return;
        }
    }
    if (!create) {
        return;
    }
    best = 0;
    idx = 0;
    for (i = 0; i < 8; i++) {
        if (arpcache[i].ip == 0) {
            idx = i;
            break;
        }
        if ((s16)(now - arpcache[i].time) > best) {
            best = now - arpcache[i].time;
            idx = i;
        }
    }
    arpcache[idx].ip = ip;
    MI_CpuCopy(mac, arpcache[idx].mac, 6);
    arpcache[idx].time = now;
}

#pragma thumb reset
