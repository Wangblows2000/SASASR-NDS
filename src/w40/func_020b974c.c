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

extern UnkStruct_02121dd8 data_02121dd8;
extern u8 data_02121e40[6];
void func_020d5174(void *dst, s32 v, u32 n);
void func_020d5368(const void *src, void *dst, u32 n);
void func_020b94b0(void *pkt, u32 len, s32 a, s32 b);

#define SWAP16_RAW(v) ((u16)(((v) >> 8) | ((v) << 8)))

#pragma thumb on

void func_020b974c(u32 ip) {
    UnkStruct_ArpPkt pkt;
    u16 v;

    func_020d5174(&pkt, 0, 0x2a);
    func_020d5174(&pkt, 0xff, 6);
    func_020d5368(data_02121e40, pkt.src, 6);
    pkt.type = 0x608;
    pkt.htype[1] = 1;
    pkt.ptype[0] = 8;
    pkt.len = 0x406;
    pkt.op[1] = 1;
    func_020d5368(data_02121e40, pkt.sha, 6);
    v = (u16)(data_02121dd8.myAddr >> 16);
    pkt.spa[0] = SWAP16_RAW(v);
    v = (u16)data_02121dd8.myAddr;
    pkt.spa[1] = SWAP16_RAW(v);
    v = (u16)(ip >> 16);
    pkt.tpa[0] = SWAP16_RAW(v);
    v = (u16)ip;
    pkt.tpa[1] = SWAP16_RAW(v);
    func_020b94b0(&pkt, 0x2a, 0, 0);
}

#pragma thumb reset
