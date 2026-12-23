#include <nitro/types.h>
#include "libs/NitroSDK/snd/snd_bank.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/snd/snd_main.h"

typedef struct UnkEnt10_020d99f0 UnkEnt10_020d99f0;
typedef struct UnkEnt11_020d99f0 UnkEnt11_020d99f0;
typedef struct UnkHdr_020d99f0 UnkHdr_020d99f0;

struct UnkHdr_020d99f0 {
    u16 a, b, c, d, e;
};

struct UnkEnt10_020d99f0 {
    u16 _0;
    u16 a, b, c, d, e, f;
};

struct UnkEnt11_020d99f0 {
    u8 _0[8];
    u16 a, b, c, d, e, f;
};

#pragma thumb on
void SND_AssignWaveArc(W187Bank *bank, int index, SNDWaveArc *arc) {
    SNDWaveArcLink *t;
    SNDi_LockMutex();
    if (bank->link[index].waveArc != NULL) {
        if (arc == bank->link[index].waveArc) {
            SNDi_UnlockMutex();
            return;
        }
        if (&bank->link[index] == bank->link[index].waveArc->topLink) {
            bank->link[index].waveArc->topLink = bank->link[index].next;
            DC_StoreRange(bank->link[index].waveArc, 0x3c);
        } else {
            SNDWaveArcLink *p = bank->link[index].waveArc->topLink;
            while (p != NULL) {
                SNDWaveArcLink *n = p->next;
                if (&bank->link[index] == n) {
                    break;
                }
                p = n;
            }
            p->next = bank->link[index].next;
            DC_StoreRange(p, sizeof(SNDWaveArcLink));
        }
    }
    t = arc->topLink;
    arc->topLink = &bank->link[index];
    bank->link[index].next = t;
    bank->link[index].waveArc = arc;
    SNDi_UnlockMutex();
    DC_StoreRange(bank, 0x3c);
    DC_StoreRange(arc, 0x3c);
}

void SND_DestroyBank(W187Bank *bank) {
    int i;
    SNDi_LockMutex();
    for (i = 0; i < 4; i++) {
        SNDWaveArc *a = bank->link[i].waveArc;
        if (a != NULL) {
            if (&bank->link[i] == a->topLink) {
                a->topLink = bank->link[i].next;
                DC_StoreRange(a, 0x3c);
            } else {
                SNDWaveArcLink *p = a->topLink;
                while (p != NULL) {
                    SNDWaveArcLink *n = p->next;
                    if (&bank->link[i] == n) {
                        break;
                    }
                    p = n;
                }
                p->next = bank->link[i].next;
                DC_StoreRange(p, sizeof(SNDWaveArcLink));
            }
        }
    }
    SNDi_UnlockMutex();
}

void SND_DestroyWaveArc(SNDWaveArc *arc) {
    SNDWaveArcLink *p;
    SNDWaveArcLink *n;
    SNDi_LockMutex();
    p = arc->topLink;
    while (p != NULL) {
        n = p->next;
        p->waveArc = NULL;
        p->next = NULL;
        DC_StoreRange(p, sizeof(SNDWaveArcLink));
        p = n;
    }
    SNDi_UnlockMutex();
}

void SND_GetFirstInstDataPos(W187Pair *p) {
    W187Pair z;
    z.a = 0;
    z.b = 0;
    *p = z;
}

BOOL SND_GetNextInstData(const SNDBankData *o, UnkOut_020d99f0 *out, UnkIter_020d99f0 *it) {
    while (it->blk < o->instCount) {
        u32 v = o->instOffset[it->blk];
        u32 off;
        out->h.type = v;
        off = v >> 8;
        switch (*(volatile u8 *)&out->h.type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            const UnkHdr_020d99f0 *p = (const UnkHdr_020d99f0 *)((u8 *)o + off);
            out->h.a = p->a;
            out->h.b = p->b;
            out->h.c = p->c;
            out->h.d = p->d;
            out->h.e = p->e;
            it->blk++;
            return TRUE;
        }
        case 0x10: {
            const u8 *b = (const u8 *)o + off;
            while (it->sub < b[1] - b[0] + 1) {
                UnkEnt10_020d99f0 *q = (UnkEnt10_020d99f0 *)(b + it->sub * 12);
                out->r.a = q->a;
                out->r.b = q->b;
                out->r.c = q->c;
                out->r.d = q->d;
                out->r.e = q->e;
                out->r.f = q->f;
                it->sub++;
                return TRUE;
            }
            break;
        }
        case 0x11: {
            const u8 *b = (const u8 *)o + off;
            while (it->sub < 8) {
                UnkEnt11_020d99f0 *q;
                if (b[it->sub] == 0) {
                    break;
                }
                q = (UnkEnt11_020d99f0 *)(b + it->sub * 12);
                out->r.a = q->a;
                out->r.b = q->b;
                out->r.c = q->c;
                out->r.d = q->d;
                out->r.e = q->e;
                out->r.f = q->f;
                it->sub++;
                return TRUE;
            }
            break;
        }
        }
        it->sub = 0;
        it->blk++;
    }
    return FALSE;
}

s32 SND_GetWaveDataCount(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x38);
}

void SND_SetWaveDataAddress(SNDBankData *p, u32 idx, u32 val) {
    SNDi_LockMutex();
    p->instOffset[idx] = val;
    DC_StoreRange(&p->instOffset[idx], 4);
    SNDi_UnlockMutex();
}

void *SND_GetWaveDataAddress(SNDBankData *p, u32 idx) {
    u32 off;
    SNDi_LockMutex();
    off = p->instOffset[idx];
    if (off != 0) {
        if (off < 0x2000000) {
            off = (u32)((u8 *)p + off);
        }
    } else {
        off = 0;
    }
    SNDi_UnlockMutex();
    return (void *)off;
}
#pragma thumb reset

