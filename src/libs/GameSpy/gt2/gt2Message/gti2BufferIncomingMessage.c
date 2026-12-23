#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    s32 len;
    u32 data;
    u16 seq;
} UnkEntry_020adc90;

typedef struct {
    u8 pad0[0x44];
    u8 f44[8];
    u32 f4c;
    u8 pad50[0xc];
    void *list;
    u8 pad60[6];
    u16 f66;
} UnkStruct_020adc90;

s32 ArrayLength(void *list);
void *ArrayNth(void *list, s32 i);
void ArrayInsertSorted(void *list, void *e, void *cmp);
s32 gti2SNDiff(s32 a, s32 b);
s32 gti2GetBufferFreeSpace(void *p);
void gti2BufferWriteData(void *p, u32 a, s32 len);
BOOL gti2SendNack(UnkStruct_020adc90 *o, u16 a, u16 b);
void gti2IncomingBufferMessageCompare(void);

BOOL gti2BufferIncomingMessage(UnkStruct_020adc90 *o, u32 data, u16 seq, u32 src, s32 len, BOOL *out) {
    UnkEntry_020adc90 e;
    s32 n;
    s32 i;
    UnkEntry_020adc90 *p;

    n = ArrayLength(o->list);
    for (i = 0; i < n; i++) {
        p = ArrayNth(o->list, i);
        if (p->seq == seq) {
            *out = FALSE;
            return TRUE;
        }
        if (gti2SNDiff(p->seq, seq) > 0) {
            break;
        }
    }
    if (gti2GetBufferFreeSpace(o->f44) < len) {
        *out = TRUE;
        return TRUE;
    }
    e.a = o->f4c;
    e.len = len;
    e.data = data;
    e.seq = seq;
    ArrayInsertSorted(o->list, &e, gti2IncomingBufferMessageCompare);
    if (n + 1 != ArrayLength(o->list)) {
        *out = TRUE;
        return TRUE;
    }
    gti2BufferWriteData(o->f44, src, len);
    if (n == 0) {
        if (!gti2SendNack(o, o->f66, seq - 1)) {
            return FALSE;
        }
    } else {
        p = ArrayNth(o->list, n);
        if (p->seq == seq) {
            p = ArrayNth(o->list, n - 1);
            if ((u16)gti2SNDiff(seq, p->seq) > 1) {
                if (!gti2SendNack(o, p->seq + 1, seq - 1)) {
                    return FALSE;
                }
            }
        }
    }
    *out = FALSE;
    return TRUE;
}

#pragma thumb reset
