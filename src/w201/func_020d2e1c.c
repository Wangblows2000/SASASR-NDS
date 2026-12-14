// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    s32 mode;
    void (*cb)(u32);
    u8 *list;
    u8 *cur;
} MbParent_020d2e1c;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 pad7[2];
    u8 seq;
} MbState_020d2e1c;

typedef struct {
    u32 ggid;
    u8 kind : 2;
    u8 ver : 6;
    u8 b5;
    u8 b6;
    u8 seq;
    u16 sum;
    u8 ba;
    u8 padb;
    u16 hc;
    u16 he;
} MbBeacon_020d2e1c;

typedef struct {
    u8 flags;
    u8 pad[0x15];
} MbUser_020d2e1c;

extern MbParent_020d2e1c data_0212954c;
extern MbState_020d2e1c data_0212956c;
extern MbBeacon_020d2e1c data_02129580;
extern u16 data_02129588[];
extern MbUser_020d2e1c data_02129590[];
extern u8 data_021295e8[];

void func_020d2df8(void);
void func_020d5040(u32 v, void *dst, u32 n);
void func_020d5058(const void *src, void *dst, u32 n);
u16 func_020d29cc(const u16 *p, s32 len);
void func_020dfcc0(u32 a, void *buf, u32 size, u32 b, u32 c, u8 d);

static inline u32 Or_020d2e1c(u32 a, u32 b) { return a | b; }

void func_020d2e1c(u32 a0, u16 a1, u8 a2) {
    u8 *pw;
    s32 i;
    u32 n;
    MbParent_020d2e1c *pp;
    u16 mask;

    if (data_0212956c.f6 != data_0212954c.cur[0x4b4]) {
        func_020d2df8();
    }
    pw = data_0212954c.cur;
    data_02129580.kind = 2;
    data_02129580.b5 = pw[0x4b3];
    data_02129580.b6 = data_0212956c.f6;
    data_02129580.ggid = *(u32 *)(pw + 0x4b8);
    data_02129580.ver = pw[0x4b5];
    data_02129580.seq = data_0212956c.seq++;
    data_02129580.ba = pw[0x358];
    data_02129580.hc = *(u16 *)(pw + 0x35a);
    data_02129580.he = *(u16 *)(pw + 0x35c);
    if (data_0212954c.mode == 0 && data_0212954c.cb != NULL) {
        data_0212954c.cb(*(u32 *)(pw + 0x4b8));
    }
    pp = &data_0212954c;
    for (i = 0; i < 8; i++) {
        data_021295e8[i] = pp->cur[0x4a8 + i];
    }
    func_020d5040(0, data_02129590, 0x58);
    n = 0;
    mask = (u16)(*(u16 *)(pp->cur + 0x4b0) ^ *(u16 *)(pp->cur + 0x35a));
    for (i = 0; i < 15; i++) {
        if (mask & (2U << i)) {
            func_020d5058(pp->cur + 0x35e + i * 0x16, &data_02129590[n], 0x16);
            *(u16 *)(pp->cur + 0x4b0) |= (u16)(2 << i);
            n++;
            if (n == 4) {
                break;
            }
        }
    }
    if (n < 4) {
        data_02129590[n].flags &= ~0xf0;
    }
    data_02129580.sum = 0;
    data_02129580.sum = func_020d29cc(data_02129588, 0x68);
    if (*(u16 *)(data_0212954c.cur + 0x4b0) == *(u16 *)(data_0212954c.cur + 0x35a)) {
        data_0212956c.f4 = 1;
    }
    func_020dfcc0(0, &data_02129580, 0x70, a0, a1, (u8)Or_020d2e1c(1, 2 | a2));
    if (data_0212954c.mode == 1 && data_0212954c.cb != NULL) {
        data_0212954c.cb(*(u32 *)(data_0212954c.cur + 0x4b8));
    }
}

#pragma thumb reset
