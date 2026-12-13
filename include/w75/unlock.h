/* w75: save-data unlock helpers (TU 0x0201300c-0x0201506c inlines them into each other). */
#ifndef W75_UNLOCK_H
#define W75_UNLOCK_H
#include <nitro/types.h>

struct W75Sub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct W75G {
    u8 pad0[8];
    W75Sub *f8;
    u8 padc[0xb08 - 0xc];
    s32 fb08;
    u8 padb0c[0x1410 - 0xb0c];
    u8 f1410;
};

struct W75Save {
    u8 pad0[0x3d];
    u8 bits[7];
};

extern "C" {
extern W75G *data_027e0064;
extern u8 data_0211498c[];
void func_0201300c(s32 id, s32 v);
void func_02014e64(W75Save *o);
}

static inline void W75_Dirty(void)
{
    if (!data_027e0064->f1410) {
        data_027e0064->f8->Refresh();
    }
}

static inline BOOL W75_IsSet(W75Save *o, s32 i)
{
    if (i < 50) {
        if ((u8)((o->bits[(u32)i >> 3] >> (i & 7)) & 1)) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return FALSE;
}

static inline u8 W75_Bit(W75Save *o, s32 i)
{
    return (u8)((o->bits[(u32)i >> 3] >> (i & 7)) & 1);
}

static inline void W75_SetData(s32 i)
{
    if (i < 50) {
        data_0211498c[(u32)i >> 3] |= (u8)(0x80 >> (i & 7));
    }
}

static inline void W75_SetBit(W75Save *o, s32 i, u8 *bits)
{
    bits[(u32)i >> 3] |= (u8)(1 << (i & 7));
}

static inline s32 W75_Count(W75Save *o)
{
    s32 i;
    s32 n = 0;
    for (i = 0; i < 50; i++) {
        if (W75_IsSet(o, i)) {
            n++;
        }
    }
    return n;
}

static inline s32 W75_Count2(W75Save *o)
{
    s32 n = 0;
    s32 i;
    for (i = 0; i < 50; i++) {
        if (W75_IsSet(o, i)) {
            n++;
        }
    }
    return n;
}

/* depth 3: leaf calls */
static inline void W75_Unlock3(W75Save *o, s32 i)
{
    if (data_027e0064->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        func_0201300c(i, 1);
        W75_SetBit(o, i, o->bits);
        W75_Dirty();
        func_02014e64(o);
    }
}

static inline void W75_Unlock2(W75Save *o, s32 i)
{
    if (data_027e0064->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->bits);
        W75_Dirty();
        if (W75_Count2(o) == 49) {
            W75_Unlock3(o, 47);
        }
    }
}

static inline void W75_Unlock1(W75Save *o, s32 i)
{
    if (data_027e0064->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->bits);
        W75_Dirty();
        if (W75_Count2(o) == 49) {
            W75_Unlock2(o, 47);
        }
    }
}

/* chain used when Unlock itself is inlined (func_02016320) */
static inline void W75_UnlockX3(W75Save *o, s32 i)
{
    if (data_027e0064->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->bits);
        W75_Dirty();
        func_02014e64(o);
    }
}

static inline void W75_UnlockX2(W75Save *o, s32 i)
{
    if (data_027e0064->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->bits);
        W75_Dirty();
        if (W75_Count(o) == 49) {
            W75_UnlockX3(o, 47);
        }
    }
}

static inline void W75_UnlockX1(W75Save *o, s32 i)
{
    if (data_027e0064->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_Bit(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->bits);
        W75_Dirty();
        if (W75_Count(o) == 49) {
            W75_UnlockX2(o, 47);
        }
    }
}

static inline void W75_UnlockX0(W75Save *o, s32 i)
{
    if (data_027e0064->fb08 == 0x10 && i != 0x1f) {
        return;
    }
    if (i < 50 && !W75_IsSet(o, i)) {
        W75_SetData(i);
        W75_SetBit(o, i, o->bits);
        W75_Dirty();
        if (W75_Count2(o) == 49) {
            W75_UnlockX1(o, 47);
        }
    }
}

#endif
