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

extern W68NetSt5 wfailed;
extern u8 CPSMyMac[];

BOOL maccmp(const u8 *a, const u8 *b);
void reg_arprequest(const u8 *mac, u32 ip, BOOL create);
void reply_arp(W68ArpPkt *p);

void dispatch_arp(W68ArpPkt *p, u32 len) {
    u16 op;
    BOOL same;
    u32 sip;
    u32 myip;
    BOOL forme;
    if (len < 0x1c) {
        return;
    }
    if (!maccmp(p->sha, CPSMyMac)) {
        return;
    }
    if (wfailed.myip == 0) {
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
    myip = *(volatile u32 *)&wfailed.myip;
    if (sip != myip) {
        same = FALSE;
    }
    forme = (myip == (((u32)W68_NTOHS(p->tpa[0]) << 16) | W68_NTOHS(p->tpa[1]))) ? TRUE : FALSE;
    if (!same) {
        reg_arprequest(p->sha, sip, forme);
    }
    if (op == 1 && forme) {
        reply_arp(p);
        return;
    }
    if (op == 2 && forme && same) {
        wfailed.f1 = 1;
    }
}

#pragma thumb reset
