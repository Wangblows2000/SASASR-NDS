#include <nitro/types.h>

typedef struct {
    u8 _0[0x24];
} UnkEnt_020dc0a0;

typedef struct {
    u32 type;
    u8 pad4[4];
    u16 f8;
    u8 padA[2];
    u8 fc;
    u8 padD[7];
    u32 f14;
    u8 f18[5];
    u8 f1d;
} UnkMsg_020dc0a0;

typedef struct {
    u8 pad0[4];
    UnkMsg_020dc0a0 msg;
} UnkPkt_020dc0a0;

typedef struct {
    UnkPkt_020dc0a0 *pkt;
    u8 pad4[0xb4];
    UnkEnt_020dc0a0 ent[16];
} UnkStruct_020dc0a0;
#define F2F0(o) (*(u16 *)((u8 *)(o) + 0x2f0))
#define F2F2(o) (*(u16 *)((u8 *)(o) + 0x2f2))

s32 WBTi_FindMissingPacket(UnkEnt_020dc0a0 *e);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

static inline void Put16(u8 *p, u16 v) {
    p[0] = v;
    p[1] = v >> 8;
}

static inline void Put32(u8 *p, u32 v) {
    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

static inline void Hdr(u8 *p, u8 t, u16 v, u8 fc) {
    p[0] = t;
    p[1] = v;
    p[2] = v >> 8;
    p[3] = fc;
}

#pragma thumb on
s32 WBTi_MakeRequest(UnkStruct_020dc0a0 *o, u8 *buf) {
    UnkMsg_020dc0a0 *m;
    s32 r = 0;
    s32 i;
    m = (o->pkt != NULL) ? &o->pkt->msg : NULL;
    if (m != NULL) {
        switch (m->type) {
        case 0:
        case 1:
        case 3:
        case 5:
        case 7:
        case 8:
        case 9:
            break;
        case 2:
            Hdr(buf, 2, m->f8, m->fc);
            Put16(buf + 4, F2F2(o));
            Put16(buf + 6, F2F0(o));
            r = 8;
            break;
        case 4:
        case 6:
            for (i = 0; i < 16; i++) {
                u32 bit = 1 << i;
                if (bit & m->f8) {
                    s32 x = WBTi_FindMissingPacket(&o->ent[i]);
                    u8 *q = buf + 8;
                    if (x == -1) {
                        Hdr(buf, 8, bit, m->fc);
                        Put32(buf + 4, m->f14);
                        r = 8;
                    } else {
                        Hdr(buf, m->type, m->f8, m->fc);
                        Put32(buf + 4, m->f14);
                        Put32(q, x);
                        r = 12;
                    }
                    if (r != 0) {
                        break;
                    }
                }
            }
            break;
        case 10:
            Hdr(buf, 10, m->f8, m->fc);
            buf[4] = m->f1d;
            MI_CpuCopy8(&m->f14, buf + 5, 9);
            r = 14;
            break;
        }
    }
    return r;
}
#pragma thumb reset
