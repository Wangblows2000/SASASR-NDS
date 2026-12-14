#include <nitro/types.h>

typedef struct {
    u8 pad0[0xba0];
    u32 fba0;
} UnkRacer_02032088;

typedef struct {
    u8 pad0[0x774];
    s32 f774;
    u8 pad778[0x77c - 0x778];
    s32 f77c;
    u8 pad780[0x798 - 0x780];
    u32 f798;
    u8 pad79c[0x7ac - 0x79c];
    u32 f7ac;
} UnkMgr_02032088;

typedef struct {
    u8 pad0[4];
    u8 type;
    u8 id;
    u8 data[1];
} UnkMsg_02032088;

extern void *data_027e018c;
extern UnkMgr_02032088 *data_027e006c;
extern UnkRacer_02032088 *data_027e0074[];

void func_020d5208(const void *, void *, u32);
void *func_02043154(void *);
u32 func_020428c0(void *, u32, u32);
void func_02042828(void *, u32);
void func_0204290c(void *, s32);
void func_020414d4(void *, UnkMsg_02032088 *);
void func_0202ce48(UnkRacer_02032088 *, void *);
void func_020297c0(UnkRacer_02032088 *);

#pragma thumb on
void func_02032088(void *unused, UnkMsg_02032088 *m)
{
    u8 buf[0x4c];
    u32 t5;
    u32 t6;
    switch (m->type) {
    case 5: {
        UnkMgr_02032088 *g = data_027e006c;
        u8 id = m->id;
        func_020d5208(m->data, &t5, 4);
        t5 = func_020428c0(func_02043154(data_027e018c), t5, id);
        if (t5 < *(vu32 *)0x02fffc3c)
            break;
        if (g->f798 == 0 || t5 < g->f798) {
            g->f798 = t5;
            func_02042828(func_02043154(data_027e018c), t5);
        }
        func_0204290c(func_02043154(data_027e018c), 0xcb);
        return;
    }
    case 6: {
        UnkMgr_02032088 *g = data_027e006c;
        u8 id = m->id;
        func_020d5208(m->data, &t6, 4);
        t6 = func_020428c0(func_02043154(data_027e018c), t6, id);
        if (t6 < *(vu32 *)0x02fffc3c)
            break;
        if (g->f798 == 0 || t6 < g->f798)
            g->f798 = t6;
        func_0204290c(func_02043154(data_027e018c), 0xcb);
        return;
    }
    case 8: {
        UnkMgr_02032088 *g = data_027e006c;
        u8 id = m->id;
        UnkRacer_02032088 *r;
        s32 i;
        for (i = 0; i < g->f774; i++) {
            r = data_027e0074[i];
            if (id == r->fba0)
                goto found;
        }
        r = 0;
    found:
        g->f7ac |= 1 << id;
        if (r == 0)
            break;
        func_020d5208(m->data, buf, 0x4c);
        func_0202ce48(r, buf);
        if (g->f77c == 3)
            func_020297c0(r);
        return;
    }
    case 4:
        func_020414d4((u8 *)func_02043154(data_027e018c) + 0x440, m);
        break;
    }
}
#pragma thumb reset
