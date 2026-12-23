#include <nitro/types.h>

typedef struct {
    u8 pad[0x50];
    u32 myAddr;
} UnkStruct_02121dd8;

typedef struct {
    u32 ip;
    u8 mac[6];
    u16 time;
} UnkStruct_ArpEntry;

typedef struct {
    u16 time;
    u8 pad[10];
} UnkStruct_ArpTime;

extern UnkStruct_02121dd8 wfailed;
extern u8 CPSMyMac[6];
extern u8 mac_broadcast[6];
extern UnkStruct_ArpEntry arpcache[8];
extern UnkStruct_ArpTime data_02121efa[8];
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
BOOL is_broadcast(u32 addr);
BOOL is_multicast(u32 addr);
u64 OS_GetTick(void);

#pragma thumb on

u8 *inq_arpcache(u32 ip) {
    u32 e = OS_DisableInterrupts();
    u8 *mac = NULL;
    u32 i;

    if (ip == 0x7f000001 || ip == wfailed.myAddr) {
        mac = CPSMyMac;
    } else if (is_broadcast(ip) || is_multicast(ip)) {
        mac = mac_broadcast;
    } else {
        for (i = 0; i < 8; i++) {
            if (ip == arpcache[i].ip) {
                data_02121efa[i].time = (u16)(OS_GetTick() >> 16);
                mac = arpcache[i].mac;
                break;
            }
        }
    }
    OS_RestoreInterrupts(e);
    return mac;
}

#pragma thumb reset
