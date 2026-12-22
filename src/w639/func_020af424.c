#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
} Flags_020af424;

typedef struct {
    u32 ip;         /* 0x0 */
    u16 port;       /* 0x4 */
    u8 pad6[2];
    u32 localIp;    /* 0x8 */
    u16 localPort;  /* 0xc */
    u8 padE[2];
} Probe_020af424;

typedef struct {
    u8 pad0[0x80];
    s32 f80;                    /* 0x80 */
    s32 f84;                    /* 0x84 */
    u8 pad88[0x94 - 0x88];
    Probe_020af424 probes[4];   /* 0x94 */
} Neg_020af424;

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} Addr_020af424;

typedef struct {
    u8 b[0x15];
} Hdr_020af424;

typedef struct {
    u8 magic[6];
    u8 version;
    u8 type;
    u32 cookie;
    u8 porttype;
    u8 clientindex;
    u8 usegameport;
    u8 localip[4];
    u8 localport[2];
    u8 rest[0x4c - 0x15];
} Pkt_020af424;

#define SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define SWAP32(x) ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) | (((x) << 24) & 0xff000000))

extern Flags_020af424 data_021214c0;
extern u8 data_0212150c[];
extern char data_0211178c[];
extern u8 data_02111854[];
extern char data_021117a4[];
extern char data_021117c8[];
extern char data_021117f8[];
extern char data_02111828[];

void *__memcpy(void *, const void *, unsigned long);
BOOL func_0209bfb0(s32 sock);
s32 func_0209bda4(s32 sock, void *buf, s32 len, s32 flags, Addr_020af424 *from, s32 *fromlen);
s32 func_0209be4c(s32 sock);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
s32 func_020e1324(const void *a, const void *b, u32 n);
char *func_020af30c(u32 ip, u16 port, s32 a);
u32 func_020af374(void);
s32 func_020af3b4(s32 sock);
void func_020af3d8(Probe_020af424 *p);

BOOL func_020af424(s32 sock, Neg_020af424 *neg) {
    Pkt_020af424 pkt;
    Addr_020af424 from;
    s32 fromlen;
    u32 ip;
    u16 port;
    s32 n;
    u8 type;
    u32 idx;

    fromlen = 8;
    if (data_021214c0.fc != 0 && data_021214c0.f8 != 0 && data_021214c0.f4 != 0 &&
        data_021214c0.f18 != 0 && data_021214c0.f0 != 0 && data_021214c0.f10 != 0 &&
        data_021214c0.f14 != 0)
        return FALSE;
    if (sock != -1 && func_0209bfb0(sock)) {
        do {
            n = func_0209bda4(sock, data_0212150c, 0x200, 0, &from, &fromlen);
            if (n == -1) {
                func_0209c578(7, 0, 8, data_0211178c, func_0209be4c(sock));
                break;
            }
            if (func_020e1324(data_0212150c, data_02111854, 6) != 0)
                return TRUE;
            type = data_0212150c[7];
            if (n < 0x15)
                return TRUE;
            if (type == 2) {
                *(Hdr_020af424 *)&pkt = *(Hdr_020af424 *)data_0212150c;
                switch (pkt.porttype) {
                case 1:
                    data_021214c0.fc = 1;
                    func_0209c578(7, 0, 0x10, data_021117a4, func_020af30c(from.addr, SWAP16(from.port), 0));
                    break;
                case 2:
                    neg->f80 = 0;
                    data_021214c0.f8 = 1;
                    func_0209c578(7, 0, 0x10, data_021117c8, func_020af30c(from.addr, SWAP16(from.port), 0));
                    break;
                case 3:
                    neg->f84 = 0;
                    data_021214c0.f4 = 1;
                    func_0209c578(7, 0, 0x10, data_021117f8, func_020af30c(from.addr, SWAP16(from.port), 0));
                    break;
                }
            } else if (type == 0xb) {
                *(Hdr_020af424 *)&pkt = *(Hdr_020af424 *)data_0212150c;
                idx = pkt.cookie;
                pkt.cookie = SWAP32(idx);
                switch (pkt.cookie) {
                case 0:
                    data_021214c0.f18 = 1;
                    break;
                case 3:
                    data_021214c0.f0 = 1;
                    break;
                case 1:
                    data_021214c0.f10 = 1;
                    break;
                case 2:
                    data_021214c0.f14 = 1;
                    break;
                }
                neg->probes[pkt.cookie].ip = func_020af374();
                neg->probes[pkt.cookie].port = SWAP16(func_020af3b4(sock));
                __memcpy(&ip, pkt.localip, 4);
                __memcpy(&port, pkt.localport, 2);
                neg->probes[pkt.cookie].localIp = ip;
                neg->probes[pkt.cookie].localPort = SWAP16(port);
                func_0209c578(7, 0, 0x10, data_02111828, pkt.cookie, func_020af30c(from.addr, SWAP16(from.port), 0));
                func_020af3d8(&neg->probes[pkt.cookie]);
            }
        } while (sock != -1 && func_0209bfb0(sock));
    }
    return TRUE;
}

#pragma thumb reset
