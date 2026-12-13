#include <nitro/types.h>

#pragma thumb on

#define W68_NTOHS(x) ((u16)(((x) >> 8) | ((x) << 8)))

typedef struct {
    u16 hw;
    u16 proto;
    u16 lens;
    u16 op;
    u8 sha[6];
    u16 spa[2];
    u8 tha[6];
    u16 tpa[2];
} W68ArpPkt;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x50 - 2];
    u32 myip;
} W68NetSt5;

extern W68NetSt5 data_02121dd8;
extern u8 data_02121e40[];

BOOL func_020b948c(const u8 *a, const u8 *b);
void func_020b9858(const u8 *mac, u32 ip, BOOL create);
void func_020ba064(W68ArpPkt *p);

void func_020ba0dc(W68ArpPkt *p, u32 len) {
    u16 op;
    BOOL same;
    u32 sip;
    u32 myip;
    BOOL forme;
    if (len < 0x1c) {
        return;
    }
    if (!func_020b948c(p->sha, data_02121e40)) {
        return;
    }
    if (data_02121dd8.myip == 0) {
        return;
    }
    if (p->hw != 0x100 || p->proto != 8 || p->lens != 0x406) {
        return;
    }
    op = W68_NTOHS(p->op);
    if (op != 1 && op != 2) {
        return;
    }
    same = TRUE;
    sip = ((u32)W68_NTOHS(p->spa[0]) << 16) | W68_NTOHS(p->spa[1]);
    myip = *(volatile u32 *)&data_02121dd8.myip;
    if (sip != myip) {
        same = FALSE;
    }
    forme = (myip == (((u32)W68_NTOHS(p->tpa[0]) << 16) | W68_NTOHS(p->tpa[1]))) ? TRUE : FALSE;
    if (!same) {
        func_020b9858(p->sha, sip, forme);
    }
    if (op == 1 && forme) {
        func_020ba064(p);
        return;
    }
    if (op == 2 && forme && same) {
        data_02121dd8.f1 = 1;
    }
}

#pragma thumb reset
