#include <nitro/types.h>

#pragma thumb on

#define GET16(p) ((u16)(((p)[0] << 8) | (p)[1]))
#define SW16(x) ((u16)(((x) >> 8) | ((x) << 8)))
/* u32 sum keeps "base + 6" and "base + 8" as separate bases indexed by off */
#define AT(p, off) ((u8 *)((u32)(p) + (off)))

typedef struct {
    u8 pad0[0x18];
    s32 (*poll)(void); /* 0x18 */
} UnkStruct_02121dd8_bc4fc;

/* DNS message header (big-endian fields) followed by the question */
typedef struct {
    u16 id;
    u16 flags;
    u16 qd;
    u16 an;
    u16 ns;
    u16 ar;
    u8 q[0x38];
} UnkDnsMsg_020bc4fc;

extern UnkStruct_02121dd8_bc4fc data_02121dd8;

void func_020bba84(u8 *buf, u32 len);
u64 func_020d7dd8(void);
BOOL func_020bbadc(void);
void func_020d6ec8(s32 ms);
u8 *func_020bb6cc(u32 *len);
u8 *func_020bc4d8(u8 *p);
void func_020bb7d8(u32 len);
void func_020d5368(const void *src, void *dst, u32 n);

/* Send one DNS query and wait for its answer. Returns the address (or 1 for a
 * PTR name copied to out, 2 if it did not fit), 0 on timeout, -1 on error. */
s32 func_020bc4fc(u8 *name, u32 type, u16 id, u8 *out, u32 outmax) {
    u32 start;
    u32 len;
    UnkDnsMsg_020bc4fc h;
    u8 *lenp;
    u8 *p;
    s32 ret;
    u8 *pkt;
    u32 c;
    u32 cnt;
    u8 *end;
    u32 rdlen;

    h.id = SW16(id);
    if (type != 0x20) {
        h.flags = 1;
    } else {
        h.flags = 0x1001;
    }
    h.qd = 0x100;
    h.an = 0;
    h.ns = 0;
    h.ar = 0;
    lenp = h.q;
    p = lenp + 1;
    len = 0;
    while ((c = *name++) != 0) {
        if (p - (u8 *)&h > 0x3c) return -1;
        if (c != '.') {
            *p++ = c;
            len++;
        } else {
            if (len == 0) continue;
            *lenp = len;
            lenp = p;
            p++;
            len = 0;
        }
    }
    *lenp = len;
    ret = 0;
    p[0] = 0;
    p[1] = type >> 8;
    p[2] = type;
    p[3] = 0;
    p[4] = 1;
    func_020bba84((u8 *)&h, p + 5 - (u8 *)&h);
    start = (u32)(func_020d7dd8() >> 16);
    while (data_02121dd8.poll() != 0 && ret == 0 && (s32)((u32)(func_020d7dd8() >> 16) - start) < 0xf) {
        if (func_020bbadc() == 0) {
            func_020d6ec8(10);
            continue;
        }
        pkt = func_020bb6cc(&len);
        if (len > 0xc && SW16(*(u16 *)pkt) == id) {
            if ((pkt[3] & 0xf) == 3) {
                ret = -1;
            } else if ((pkt[3] & 0xf) == 0) {
                end = pkt + len;
                cnt = GET16(pkt + 4);
                pkt += 0xc;
                while (cnt-- != 0) pkt = func_020bc4d8(pkt) + 4;
                while (pkt < end) {
                    pkt = func_020bc4d8(pkt);
                    rdlen = GET16(pkt + 8);
                    if (type == GET16(pkt)) {
                        if (type != 0xc) {
                            /* last four bytes of the record data */
                            ret = ((u32)GET16(AT(pkt + 6, rdlen)) << 16) | GET16(AT(pkt + 8, rdlen));
                        } else if (rdlen <= outmax) {
                            func_020d5368(pkt + 10, out, rdlen);
                            ret = 1;
                        } else {
                            ret = 2;
                        }
                        break;
                    }
                    pkt += rdlen + 10;
                }
            }
        }
        func_020bb7d8(len);
    }
    return ret;
}

#pragma thumb reset
