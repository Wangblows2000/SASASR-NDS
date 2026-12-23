#include <nitro/types.h>

#pragma thumb on

#define GET16(p) ((u16)(((p)[0] << 8) | (p)[1]))
#define GET32(p) (((u32)GET16(p) << 16) | GET16((p) + 2))
#define SW16(x) ((u16)(((x) >> 8) | ((x) << 8)))

typedef struct {
    u8 pad0[0xc];
    u32 flags;               /* 0x0c */
    u32 mask;                /* 0x10 */
    u8 pad14[4];
    s32 (*poll)(void);       /* 0x18 */
    u32 server;              /* 0x1c */
    u8 pad20[0xc];
    u32 gw;                  /* 0x2c */
    u8 pad30[8];
    u32 offer;               /* 0x38 */
    u32 lease;               /* 0x3c */
    u8 pad40[0x10];
    u32 ip;                  /* 0x50 */
    u8 pad54[0x1c];
    u32 dns1;                /* 0x70 */
    u32 dns2;                /* 0x74 */
} UnkStruct_02121dd8_bc184;

extern UnkStruct_02121dd8_bc184 wfailed;
extern u8 kDhcpTimeouts_network[];
extern u8 CPSMyMac[];

u64 OS_GetTick(void);
BOOL CPS_SocGetLength(void);
void OS_YieldThread__(void);
u8 *CPS_SocRead(u32 *len);
s32 maccmp(const u8 *a, const u8 *b);
void CPS_SocConsume(u32 len);

s32 dhcp_analyze_response(u32 xid, s32 n) {
    u32 timeout;
    u32 start;
    u32 len;
    s32 ret;
    u8 *pkt;
    u8 *p;
    u8 *end;
    u32 yi;
    s32 code;
    u32 f2;

    timeout = kDhcpTimeouts_network[n] * 7;
    start = (u32)(OS_GetTick() >> 16);
    ret = 0;
    while (wfailed.poll() != 0 && ret == 0 && (s32)((u32)(OS_GetTick() >> 16) - start) < (s32)timeout) {
        if (CPS_SocGetLength() == 0) {
            OS_YieldThread__();
            continue;
        }
        pkt = CPS_SocRead(&len);
        if (len > 0xf0 && pkt[0] == 2 &&
            xid == (((u32)SW16(*(u16 *)(pkt + 4)) << 16) | SW16(*(u16 *)(pkt + 6))) &&
            maccmp(pkt + 0x1c, CPSMyMac) == 0) {
            ret = 3;
            yi = GET32(pkt + 0x10);
            end = pkt + len;
            if (pkt[0xec] == 0x63 && pkt[0xed] == 0x82 && pkt[0xee] == 0x53 && (p = pkt + 0xf0, pkt[0xef] == 0x63)) {
                f2 = wfailed.flags & 2;
                while (p < end && (code = *p++) != 0xff) {
                    if (code == 0) continue;
                    switch (code) {
                    case 1:
                        wfailed.mask = GET32(p + 1);
                        break;
                    case 3:
                        wfailed.gw = GET32(p + 1);
                        break;
                    case 6:
                        if (f2 == 0) {
                            wfailed.dns2 = (p[0] < 8) ? 0 : GET32(p + 5);
                            wfailed.dns1 = GET32(p + 1);
                        }
                        break;
                    case 0x33:
                        wfailed.lease = GET32(p + 1);
                        break;
                    case 0x35:
                        switch (p[1]) {
                        case 2:
                            wfailed.offer = yi;
                            ret = 1;
                            break;
                        case 5:
                            wfailed.ip = yi;
                            ret = 2;
                            break;
                        }
                        break;
                    case 0x36:
                        wfailed.server = GET32(p + 1);
                        break;
                    }
                    p += p[0] + 1;
                }
            }
        }
        CPS_SocConsume(len);
    }
    return ret;
}

#pragma thumb reset
