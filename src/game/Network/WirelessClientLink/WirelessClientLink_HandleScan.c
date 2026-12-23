// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 f0;
} UnkEnt_020466b4;

typedef struct {
    u16 f0;
    u8 pad2[0x3c - 2];
    u16 f3c;
    u8 pad3e[2];
    u16 f40;
    u8 pad42[2];
    u32 f44;
    u16 f48;
    u8 f4a;
} UnkBss_020466b4;

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u16 f8;
    u8 pada[4];
    u16 fe;
    UnkBss_020466b4 *f10[1];
} UnkMsg_020466b4;

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u8 pad10[0x31a8 - 0x10];
    u32 f31a8;
    u8 pad31ac[4];
    void *f31b0;
    u8 pad31b4[0x3eb0 - 0x31b4];
    UnkEnt_020466b4 *f3eb0[16];
    u32 f3ef0;
    u8 pad3ef4[0x3f10 - 0x3ef4];
    u16 f3f10;
    u8 pad3f12[5];
    u8 f3f17;
    u8 f3f18;
    u8 f3f19;
} UnkObj_020466b4;


extern "C" {
void NetErrorScreen_Show(s32 a);
void NetEventQueue_PushSimple(u32 q, s32 v);
void WirelessClientLink_StartScan(UnkObj_020466b4 *o);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 s);
void MIi_CpuCopy32(const void *src, void *dst, u32 n);
void DC_InvalidateRange(void *p, u32 n);
void WirelessClientLink_AddHost(UnkObj_020466b4 *o, UnkBss_020466b4 *p, u32 now);
}
#pragma thumb on
static inline u32 Now_020466b4(void)
{
    return *(vu32 *)0x02fffc3c;
}


static inline BOOL IsMode2_020466b4(void)
{
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline void Prune_020466b4(UnkObj_020466b4 *o, u32 now)
{
    u32 i;
    s32 s;
    UnkEnt_020466b4 *tmp;

    for (i = 0; i < o->f3ef0; i++) {
        if (now - o->f3eb0[i]->f0 > 900) {
            s = OS_DisableInterrupts();
            if (i + 1 < 16) {
                tmp = o->f3eb0[i];
                MIi_CpuCopy32(&o->f3eb0[i + 1], &o->f3eb0[i], (15 - i) * 4);
                o->f3eb0[15] = tmp;
            }
            o->f3ef0--;
            OS_RestoreInterrupts(s);
        }
    }
}

static inline BOOL CheckA_020466b4(UnkBss_020466b4 *p)
{
    u16 t = p->f3c;
    if (t >= 0x10 && t <= 0x80 && t == p->f4a + 0x10 && p->f40 == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL CheckB_020466b4(UnkBss_020466b4 *p)
{
    BOOL r = FALSE;
    if (CheckA_020466b4(p) && p->f0 == ((u32)(p->f3c + 1) + 0x40) >> 1) {
        r = TRUE;
    }
    return r;
}

static inline BOOL IsMatch_020466b4(UnkObj_020466b4 *o, UnkBss_020466b4 *p)
{
    BOOL r = FALSE;
    if (CheckB_020466b4(p) && p->f44 == 0x008002d2) {
        r = TRUE;
    }
    if (r && o->f3f17 != 0) {
        r = p->f48 == o->f3f10 ? TRUE : FALSE;
    }
    return r;
}

extern "C" void WirelessClientLink_HandleScan(UnkObj_020466b4 *o, UnkMsg_020466b4 *m)
{
    u16 t;
    s32 i;
    u32 now;
    BOOL ok;
    UnkBss_020466b4 *p;

    o->f3f19 = 0;
    t = m->f2;
    if (o->f31a8 == 0) {
        switch (t) {
        case 0:
        case 2:
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            if (IsMode2_020466b4()) {
                NetErrorScreen_Show(0);
            }
            NetEventQueue_PushSimple(o->fc, 0xf);
            o->f31a8 = t;
            break;
        }
    }
    if (m->f2 == 1) {
        if (o->f3f18 != 0) {
            WirelessClientLink_StartScan(o);
        }
        return;
    }
    now = Now_020466b4();
    switch (m->f8) {
    case 4:
        if (o->f3f18 != 0) {
            Prune_020466b4(o, now);
            WirelessClientLink_StartScan(o);
        }
        break;
    case 5:
        DC_InvalidateRange(o->f31b0, 0x400);
        for (i = 0; i < m->fe; i++) {
            p = m->f10[i];
            ok = IsMatch_020466b4(o, p);
            if (ok) {
                WirelessClientLink_AddHost(o, p, now);
            }
        }
        Prune_020466b4(o, now);
        if (o->f3f18 != 0) {
            WirelessClientLink_StartScan(o);
        }
        break;
    }
}

#pragma thumb reset
