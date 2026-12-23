#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStrm_020c85cc {
    u8 pad0[0xc8];
    u8 fmt;      /* 0xc8 */
    u8 pad_c9;
    u8 numCh;    /* 0xca */
    u8 pad_cb;
    u16 rate;    /* 0xcc */
    u16 timer;   /* 0xce */
    u8 padd0[0xf0 - 0xd0];
    u8 vol[0x118 - 0xf0]; /* 0xf0 */
    u32 b0 : 1;  /* 0x118 */
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 f11c;    /* 0x11c */
    u32 f120;    /* 0x120 */
    u32 f124;    /* 0x124 */
    s32 n128;    /* 0x128 */
    u8 len;      /* 0x12c */
    u8 pad12d;
    u8 name[6];  /* 0x12e */
    void *buf;   /* 0x134 */
    u32 size;    /* 0x138 */
    u32 f13c;
    u32 f140;
    u32 f144;
    u32 f148;
    u32 f14c;
    u8 pad150[0x15c - 0x150];
    u32 f15c;
    u32 f160;
    u32 f164;
    u32 f168;
    BOOL (*setup)(struct UnkStrm_020c85cc *, u32); /* 0x16c */
    void (*cb)(struct UnkStrm_020c85cc *); /* 0x170 */
} UnkStrm_020c85cc;

typedef struct UnkInfo_020c85cc {
    u32 f0;
    u8 f4;
    u8 pad5[2];
    u8 f7;
} UnkInfo_020c85cc;

UnkStrm_020c85cc *AllocPlayer(void *handle, int idx, s32 prio);
void ArcStrm_SetSourceFuncs(UnkStrm_020c85cc *e, u32 v);
void FreePlayer(UnkStrm_020c85cc *e);
void NNSi_SndFaderInit(void *p);
void NNSi_SndFaderSet(void *p, int v, int n);
BOOL AllocChannel(UnkStrm_020c85cc *e, int ch, u8 *name);
BOOL NNS_SndStrmSetup(UnkStrm_020c85cc *e, int fmt, void *buf, u32 size, u16 timer, int n, void (*cb)(void *), void *arg);
void FreeChannel(UnkStrm_020c85cc *e);
void NNS_SndStrmSetChannelPan(UnkStrm_020c85cc *e, int ch, int pan);
void ArcStrm_StreamCallback(void *arg);

BOOL ArcStrm_Prepare(void *handle, UnkInfo_020c85cc *info, int idx, s32 prio, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9) {
    UnkStrm_020c85cc *e;
    int fmt;
    int ch;

    e = AllocPlayer(handle, idx, prio);
    if (e == 0) {
        return FALSE;
    }
    ArcStrm_SetSourceFuncs(e, info->f0);
    if (!e->setup(e, info->f0)) {
        FreePlayer(e);
        return FALSE;
    }
    e->f168 = (u32)(((u64)e->rate * a5) / 1000);
    if (e->f168 != 0 && e->fmt == 2) {
        e->b4 = 1;
    } else {
        e->b4 = 0;
    }
    e->f11c = 4;
    e->b5 = 0;
    e->b1 = 0;
    e->f120 = 0;
    e->b2 = 0;
    e->b3 = 0;
    e->f124 = 0;
    e->f13c = a6;
    e->f140 = a7;
    e->f144 = a8;
    e->f148 = a9;
    e->f14c = a4;
    e->f164 = 0;
    e->f15c = info->f4;
    e->f160 = 0x7f;
    NNSi_SndFaderInit(e->vol);
    NNSi_SndFaderSet(e->vol, 0x7f << 8, 1);
    switch (e->fmt) {
    case 0:
        fmt = 0;
        break;
    case 1:
    case 2:
        fmt = 1;
        break;
    }
    ch = e->numCh;
    if (info->f7 & 1) {
        ch = 2;
    }
    if (ch > e->len) {
        ch = e->len;
    }
    e->b6 = (ch == 1);
    if (!AllocChannel(e, ch, e->name)) {
        e->cb(e);
        FreePlayer(e);
        return FALSE;
    }
    if (!NNS_SndStrmSetup(e, fmt, e->buf, e->size * ch / e->len, e->timer, 4, ArcStrm_StreamCallback, e)) {
        FreeChannel(e);
        e->cb(e);
        FreePlayer(e);
        return FALSE;
    }
    if (ch == 2) {
        NNS_SndStrmSetChannelPan(e, 0, 0);
        NNS_SndStrmSetChannelPan(e, 1, 0x7f);
    }
    return TRUE;
}

#pragma thumb reset
