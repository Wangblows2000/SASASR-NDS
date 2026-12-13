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

extern W68NetSt data_02121dd8;
extern W68Arp data_02121ef0[8];

BOOL func_020b93b0(u32 ip);
BOOL func_020b9420(u32 ip);
u64 func_020d7dd8(void);
void func_020d5368(const void *src, void *dst, u32 n);

void func_020b9858(const u8 *mac, u32 ip, BOOL create) {
    u16 now;
    u32 i;
    u32 idx;
    u16 best;
    if (ip == 0x7f000001 || ip == data_02121dd8.myip) {
        return;
    }
    if (!func_020b93b0(ip)) {
        return;
    }
    if (func_020b9420(ip)) {
        return;
    }
    now = (u16)(func_020d7dd8() >> 16);
    for (i = 0; i < 8; i++) {
        if (data_02121ef0[i].ip == ip) {
            data_02121ef0[i].time = now;
            func_020d5368(mac, data_02121ef0[i].mac, 6);
            return;
        }
    }
    if (!create) {
        return;
    }
    best = 0;
    idx = 0;
    for (i = 0; i < 8; i++) {
        if (data_02121ef0[i].ip == 0) {
            idx = i;
            break;
        }
        if ((s16)(now - data_02121ef0[i].time) > best) {
            best = now - data_02121ef0[i].time;
            idx = i;
        }
    }
    data_02121ef0[idx].ip = ip;
    func_020d5368(mac, data_02121ef0[idx].mac, 6);
    data_02121ef0[idx].time = now;
}

#pragma thumb reset
