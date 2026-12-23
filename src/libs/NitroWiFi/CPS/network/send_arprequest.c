#include <nitro/types.h>

typedef struct {
    u8 dst[6];
    u8 src[6];
    u16 type;
    u8 htype[2];
    u8 ptype[2];
    u16 len;
    u8 op[2];
    u8 sha[6];
    u16 spa[2];
    u8 tha[6];
    u16 tpa[2];
} UnkStruct_ArpPkt;

typedef struct {
    u8 pad[0x50];
    u32 myAddr;
} UnkStruct_02121dd8;

extern UnkStruct_02121dd8 wfailed;
extern u8 CPSMyMac[6];
void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy(const void *src, void *dst, u32 n);
void send_packet(void *pkt, u32 len, s32 a, s32 b);

#define SWAP16_RAW(v) ((u16)(((v) >> 8) | ((v) << 8)))

#pragma thumb on

void send_arprequest(u32 ip) {
    UnkStruct_ArpPkt pkt;
    u16 v;

    MI_CpuFill8(&pkt, 0, 0x2a);
    MI_CpuFill8(&pkt, 0xff, 6);
    MI_CpuCopy(CPSMyMac, pkt.src, 6);
    pkt.type = 0x608;
    pkt.htype[1] = 1;
    pkt.ptype[0] = 8;
    pkt.len = 0x406;
    pkt.op[1] = 1;
    MI_CpuCopy(CPSMyMac, pkt.sha, 6);
    v = (u16)(wfailed.myAddr >> 16);
    pkt.spa[0] = SWAP16_RAW(v);
    v = (u16)wfailed.myAddr;
    pkt.spa[1] = SWAP16_RAW(v);
    v = (u16)(ip >> 16);
    pkt.tpa[0] = SWAP16_RAW(v);
    v = (u16)ip;
    pkt.tpa[1] = SWAP16_RAW(v);
    send_packet(&pkt, 0x2a, 0, 0);
}

#pragma thumb reset
