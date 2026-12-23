#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off

typedef struct {
    u8 pad0[0x1d4];
    void *rkey;                 /* 0x1d4 */
    u8 pad1d8[0x2e4 - 0x1d8];
    u8 rseq[8];                 /* 0x2e4 */
    u8 pad2ec[0x454 - 0x2ec];
    u8 server;                  /* 0x454 */
    u8 state;                   /* 0x455 */
    u8 appdata;                 /* 0x456 */
    u8 pad457[0x5ac - 0x457];
    u8 certreq;                 /* 0x5ac */
    u8 pad5ad[0x824 - 0x5ad];
    u8 *rec;                    /* 0x824 */
    u32 reclen;                 /* 0x828 */
    u32 recoff;                 /* 0x82c */
} UnkStruct_020bdf28;

extern void (*CPSiFree)(void *p);

s32 make_plaintext(UnkStruct_020bdf28 *s, u8 *rec);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void client_hello(UnkStruct_020bdf28 *s, u8 *p);
void rcv_client_key_exchange(UnkStruct_020bdf28 *s, u8 *p);
void rcv_server_hello(UnkStruct_020bdf28 *s, u8 *p);
void rcv_certificate(UnkStruct_020bdf28 *s, u8 *p);
void rcv_finished(UnkStruct_020bdf28 *s, u8 *p);
void update_digest(UnkStruct_020bdf28 *s, u8 *p, u32 n);

static inline u32 Add_020bdf28(u32 a, u32 b) {
    return a + b;
}

void parse_record_in_buf(UnkStruct_020bdf28 *s, u8 *rec) {
    u32 n;
    u8 state;
    u32 type;
    u32 len;
    u8 *p;
    s32 hlen;
    s32 htype;

    state = s->state;
    if (state == 9) {
        CPSiFree(rec);
        return;
    }
    type = rec[0];
    len = (rec[3] << 8) + rec[4] + 5;
    if (s->rkey != 0) {
        if (((state == 7 || state == 8) && type != 0x15) || (type == 0x15 && len > 7)) {
            len = make_plaintext(s, rec);
            state = s->state;
            if (state == 9) {
                CPSiFree(rec);
                return;
            }
        }
    }
    p = rec + 5;
    len -= 5;
    switch (type) {
    case 0x14:
        if (s->rkey == 0) {
            s->state = 9;
            break;
        }
        MI_CpuFill8(s->rseq, 0, 8);
        s->state = 7;
        break;
    case 0x15:
        if (len == 2 && p[0] != 2) break;
        s->state = 9;
        break;
    case 0x16:
        if (len < 4) {
            s->state = 9;
            break;
        }
        do {
            htype = p[0];
            hlen = Add_020bdf28(p[3], Add_020bdf28(p[1] << 16, p[2] << 8));
            if (hlen > len) {
                s->state = 9;
                break;
            }
            p += 4;
            switch (htype) {
            case 1:
                if (s->server && state == 0) {
                    client_hello(s, p);
                } else {
                    s->state = 9;
                }
                break;
            case 0x10:
                if (s->server) {
                    rcv_client_key_exchange(s, p);
                } else {
                    s->state = 9;
                }
                break;
            case 2:
                if (hlen >= 0x26 && !s->server) {
                    rcv_server_hello(s, p);
                } else {
                    s->state = 9;
                }
                break;
            case 0xb:
                if (state == 2 && !s->server) {
                    rcv_certificate(s, p);
                    s->certreq = 0;
                } else {
                    s->state = 9;
                }
                break;
            case 0xd:
                if (state == 3 && !s->server) {
                    s->certreq = 1;
                } else {
                    s->state = 9;
                }
                break;
            case 0xe:
                if (!s->server && state == 3) {
                    s->state = 4;
                } else {
                    s->state = 9;
                }
                break;
            case 0x14:
                rcv_finished(s, p);
                break;
            default:
                s->state = 9;
                break;
            }
            if (s->state != 9) {
                n = hlen + 4;
                update_digest(s, p - 4, n);
                p += hlen;
                len -= n;
            }
            if (len == 0) break;
            state = s->state;
        } while (state != 9);
        break;
    case 0x17:
        if (state != 8) {
            s->state = 9;
            break;
        }
        s->rec = rec;
        s->recoff = 5;
        s->reclen = len + 5;
        s->appdata = 1;
        return;
    default:
        s->state = 9;
        break;
    }
    CPSiFree(rec);
}

#pragma thumb reset
