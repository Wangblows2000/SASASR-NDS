#include <nitro/types.h>

#pragma thumb on

#define W68_NTOHS(x) ((u16)(((x) >> 8) | ((x) << 8)))

typedef struct W68UdpCb W68UdpCb;
typedef BOOL (*W68UdpRecvFn)(void *buf, u32 len, W68UdpCb *cb);

struct W68UdpCb {
    void *f0;
    int f4;
    u8 type;
    u8 pad9;
    u16 lport;
    u8 padc[0x14 - 0xc];
    u32 laddr;
    u16 rport;
    u8 pad1a[2];
    u32 raddr;
    u8 pad20[0x44 - 0x20];
    W68UdpRecvFn recv;
    u32 bufsize;
    void *buf;
    u32 rlen;
};

typedef struct W68UdpSock W68UdpSock;
struct W68UdpSock {
    u8 pad0[0x68];
    W68UdpSock *next;
    u8 pad6c[0xa4 - 0x6c];
    W68UdpCb *cb;
};

typedef struct {
    u8 pad0[8];
    W68UdpSock *head;
} W68SockList;

typedef struct {
    u16 sport;
    u16 dport;
    u16 len;
    u16 csum;
} W68UdpHdr;

typedef struct {
    u8 pad0[0xc];
    u16 src[2];
    u16 dst[2];
} W68IpHdr;

extern W68SockList OSi_ThreadInfo;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
int check_tcpudpsum(void *p, u32 len, W68IpHdr *ip, int proto);
void MI_CpuCopy(const void *src, void *dst, u32 n);
void OS_WakeupThreadDirect(void *t);

void dispatch_udp(W68IpHdr *ip, W68UdpHdr *udp, u32 len) {
    u32 en;
    W68UdpSock *s;
    W68UdpCb *cb;
    if (len < 8 || (udp->csum != 0 && check_tcpudpsum(udp, len, ip, 0x11) != 0)) {
        return;
    }
    en = OS_DisableInterrupts();
    for (s = OSi_ThreadInfo.head; s != NULL; s = s->next) {
        cb = s->cb;
        if (cb != NULL && cb->f0 != NULL && cb->type == 0xa && cb->lport == W68_NTOHS(udp->dport) &&
            (cb->rport == 0 || cb->rport == W68_NTOHS(udp->sport)) &&
            (cb->raddr == 0 || cb->raddr == 0xffffffff ||
             cb->raddr == (((u32)W68_NTOHS(ip->src[0]) << 16) | W68_NTOHS(ip->src[1])))) {
            cb->laddr = ((u32)W68_NTOHS(ip->dst[0]) << 16) | W68_NTOHS(ip->dst[1]);
            if (cb->raddr == 0) {
                cb->raddr = ((u32)W68_NTOHS(ip->src[0]) << 16) | W68_NTOHS(ip->src[1]);
                cb->rport = W68_NTOHS(udp->sport);
            }
            if (cb->rlen == 0) {
                len -= 8;
                if (len > cb->bufsize) {
                    cb->rlen = cb->bufsize;
                } else {
                    cb->rlen = len;
                }
                MI_CpuCopy((u8 *)udp + 8, cb->buf, cb->rlen);
                if (cb->f4 == 3) {
                    cb->f4 = 0;
                    OS_WakeupThreadDirect(cb->f0);
                } else if (cb->recv != NULL && cb->recv(cb->buf, cb->rlen, cb)) {
                    cb->rlen = 0;
                }
            }
            break;
        }
    }
    OS_RestoreInterrupts(en);
}

#pragma thumb reset
