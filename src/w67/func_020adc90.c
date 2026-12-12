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

s32 func_0209ae5c(void *list);
void *func_0209ae60(void *list, s32 i);
void func_0209aed4(void *list, void *e, void *cmp);
s32 func_020ad7a0(s32 a, s32 b);
s32 func_020acd14(void *p);
void func_020acd44(void *p, u32 a, s32 len);
BOOL func_020ae9d8(UnkStruct_020adc90 *o, u16 a, u16 b);
void func_020adc84(void);

BOOL func_020adc90(UnkStruct_020adc90 *o, u32 data, u16 seq, u32 src, s32 len, BOOL *out) {
    UnkEntry_020adc90 e;
    s32 n;
    s32 i;
    UnkEntry_020adc90 *p;

    n = func_0209ae5c(o->list);
    for (i = 0; i < n; i++) {
        p = func_0209ae60(o->list, i);
        if (p->seq == seq) {
            *out = FALSE;
            return TRUE;
        }
        if (func_020ad7a0(p->seq, seq) > 0) {
            break;
        }
    }
    if (func_020acd14(o->f44) < len) {
        *out = TRUE;
        return TRUE;
    }
    e.a = o->f4c;
    e.len = len;
    e.data = data;
    e.seq = seq;
    func_0209aed4(o->list, &e, func_020adc84);
    if (n + 1 != func_0209ae5c(o->list)) {
        *out = TRUE;
        return TRUE;
    }
    func_020acd44(o->f44, src, len);
    if (n == 0) {
        if (!func_020ae9d8(o, o->f66, seq - 1)) {
            return FALSE;
        }
    } else {
        p = func_0209ae60(o->list, n);
        if (p->seq == seq) {
            p = func_0209ae60(o->list, n - 1);
            if ((u16)func_020ad7a0(seq, p->seq) > 1) {
                if (!func_020ae9d8(o, p->seq + 1, seq - 1)) {
                    return FALSE;
                }
            }
        }
    }
    *out = FALSE;
    return TRUE;
}

#pragma thumb reset
