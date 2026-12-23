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

extern void (*data_02121e1c)(void *p);

s32 func_020bdb7c(UnkStruct_020bdf28 *s, u8 *rec);
void func_020d5174(void *dst, s32 v, u32 n);
void func_020bd55c(UnkStruct_020bdf28 *s, u8 *p);
void func_020bd958(UnkStruct_020bdf28 *s, u8 *p);
void func_020bd3bc(UnkStruct_020bdf28 *s, u8 *p);
void func_020bd1b0(UnkStruct_020bdf28 *s, u8 *p);
void func_020bdab0(UnkStruct_020bdf28 *s, u8 *p);
void func_020bdf08(UnkStruct_020bdf28 *s, u8 *p, u32 n);

static inline u32 Add_020bdf28(u32 a, u32 b) {
    return a + b;
}

void func_020bdf28(UnkStruct_020bdf28 *s, u8 *rec) {
    u32 n;
    u8 state;
    u32 type;
    u32 len;
    u8 *p;
    s32 hlen;
    s32 htype;

    state = s->state;
    if (state == 9) {
        data_02121e1c(rec);
        return;
    }
    type = rec[0];
    len = (rec[3] << 8) + rec[4] + 5;
    if (s->rkey != 0) {
        if (((state == 7 || state == 8) && type != 0x15) || (type == 0x15 && len > 7)) {
            len = func_020bdb7c(s, rec);
            state = s->state;
            if (state == 9) {
                data_02121e1c(rec);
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
        func_020d5174(s->rseq, 0, 8);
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
                    func_020bd55c(s, p);
                } else {
                    s->state = 9;
                }
                break;
            case 0x10:
                if (s->server) {
                    func_020bd958(s, p);
                } else {
                    s->state = 9;
                }
                break;
            case 2:
                if (hlen >= 0x26 && !s->server) {
                    func_020bd3bc(s, p);
                } else {
                    s->state = 9;
                }
                break;
            case 0xb:
                if (state == 2 && !s->server) {
                    func_020bd1b0(s, p);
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
                func_020bdab0(s, p);
                break;
            default:
                s->state = 9;
                break;
            }
            if (s->state != 9) {
                n = hlen + 4;
                func_020bdf08(s, p - 4, n);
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
    data_02121e1c(rec);
}

#pragma thumb reset
