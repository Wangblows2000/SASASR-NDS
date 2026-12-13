#include <nitro/types.h>

typedef struct {
    u8 pad0[0x120];
    u8 f120;
} Owner_02036a70;

typedef BOOL (*Cb_02036a70)(Owner_02036a70 *);
typedef void (*Cb2_02036a70)(Owner_02036a70 *);

typedef struct {
    u32 key;
    u32 next;
    u32 snd[3];
    u32 f14;
    s32 f18;
    s32 f1c;
    u8 f20;
    u8 pad21[3];
    Cb_02036a70 f24;
    Cb2_02036a70 f28;
} Ent_02036a70;

typedef struct {
    u8 pad0[8];
    Owner_02036a70 *f8;
    u8 padc[0x218 - 0xc];
    s32 f218;
    s32 f21c;
    u32 f220;
    s32 f224;
    u8 f228;
    u8 f229;
} Obj_02036a70;

typedef struct {
    u8 pad0[0x11];
    u8 f11;
    u8 pad12[0x1c - 0x12];
    s32 f1c;
} Disp_02036a70;

typedef struct {
    u8 pad0[0x11d];
    u8 f11d;
} G_02036a70;

extern u8 data_02118c0c[];
extern s32 *data_02114f18;
extern void *data_021151ec;
extern void *data_027e006c;
extern Ent_02036a70 data_02107998[];
extern Disp_02036a70 *data_021151c4;
extern G_02036a70 *data_027e0064;

void func_02064b84(void *, u32, s32);
void func_02064ba8(void *, u32, s32);
void func_02064c18(void *, u32, u32);
BOOL func_02064ac0(void *, u32, u32, u32, s32, s32);
void func_020d86f4(void);
s32 func_0203c8f8(void *);
void func_0203c8fc(void *, s32);
void func_02030e4c(void *, s32);

static inline Ent_02036a70 *Find_02036a70(u32 key)
{
    Ent_02036a70 *e = data_02107998;
    int i;
    for (i = 0; i < 9; i++, e++) {
        if (e->key == key) {
            return e;
        }
    }
    return NULL;
}

static inline BOOL CanPlay_02036a70(Owner_02036a70 *p)
{
    if (p->f120 == 0) {
        return FALSE;
    }
    if (data_021151c4->f11 != 0) {
        return FALSE;
    }
    if (data_021151c4->f1c != 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL Done_02036a70(void)
{
    s32 *p = data_02114f18;
    BOOL ret;
    if (func_0203c8f8(data_021151ec) == 0) {
        func_0203c8fc(data_021151ec, 0);
        ret = FALSE;
    } else {
        return FALSE;
    }
    if (*p == 1) {
        ret = TRUE;
    }
    return ret;
}

static inline void Start_02036a70(Obj_02036a70 *o, void *snd)
{
    if (!func_02064ac0(data_02118c0c, 0x985267b3, 0x87ea5032, 0xd5af5591, 0, 1)) {
        func_020d86f4();
    }
    func_02064ba8(snd, 0x63525427, 1);
    func_02064ba8(snd, 0xaeb4c614, 1);
    o->f229 = 1;
    o->f224 = 0;
    func_02030e4c(data_027e006c, 1);
}

#pragma thumb on

void func_02036a70(Obj_02036a70 *o)
{
    void *snd = data_02118c0c;
    Ent_02036a70 *e;

    if (o->f229) {
        o->f224++;
        if (o->f224 >= 60) {
            if (o->f224 == 60) {
                func_02064b84(snd, 0x63525427, 1);
                func_02064b84(snd, 0xaeb4c614, 1);
            }
            if (Done_02036a70()) {
                func_02030e4c(data_027e006c, 0);
                if (!func_02064ac0(data_02118c0c, 0x985267b3, 0xcf96ea4e, 0x06d2f3e6, 0, 1)) {
                    func_020d86f4();
                }
                o->f229 = 0;
                return;
            }
        }
        return;
    } else {
        e = Find_02036a70(o->f220);
        if (e != NULL) {
            if (o->f228 == 0) {
                o->f218++;
                if (o->f218 >= e->f18) {
                    o->f228 = e->f24(o->f8);
                    if (*(volatile u8 *)&o->f228 != 0) {
                        o->f218 = 0;
                    }
                }
                if (o->f228 == 0) {
                    o->f21c++;
                    if (o->f21c >= 600 && CanPlay_02036a70(o->f8)
                        && (o->f220 != 8 || o->f21c >= 0x708)
                        && e->snd[data_027e0064->f11d] != 0) {
                        Start_02036a70(o, snd);
                        o->f21c = 0;
                        return;
                    }
                }
            } else if (e->f20 == 0 || o->f218 > 0 || !e->f24(o->f8)) {
                o->f218++;
                if (o->f218 >= e->f1c && CanPlay_02036a70(o->f8)) {
                    o->f220 = e->next;
                    e = Find_02036a70(o->f220);
                    if (e != NULL) {
                        if (e->f28) {
                            e->f28(o->f8);
                        }
                        if (e->snd[data_027e0064->f11d] != 0 || e->f14 != 0) {
                            u32 b = e->f14;
                            u32 a = e->snd[*(volatile u8 *)&data_027e0064->f11d];
                            if (a) {
                                func_02064b84(snd, 0xde9ca6c4, 1);
                                func_02064c18(snd, 0xde9ca6c4, a);
                            } else {
                                func_02064ba8(data_02118c0c, 0xde9ca6c4, 1);
                            }
                            if (b) {
                                func_02064b84(snd, 0xbc08e2bc, 1);
                                func_02064c18(snd, 0xbc08e2bc, b);
                            } else {
                                func_02064ba8(data_02118c0c, 0xbc08e2bc, 1);
                            }
                            Start_02036a70(o, snd);
                        }
                        o->f228 = 0;
                        o->f218 = 0;
                        o->f21c = 0;
                    }
                }
            }
        }
    }
}

#pragma thumb reset
