#include <nitro/types.h>

typedef struct UnkSub_020ddcb0 {
    u32 f00;
    u8 *buf;    /* 0x04 */
    u32 f08;
    u32 f0c;    /* 0x0c */
    u32 f10;    /* 0x10 */
    u32 f14;    /* 0x14 */
    u32 f18;    /* 0x18 */
    u32 off0;   /* 0x1c */
    u32 len0;   /* 0x20 */
    u32 off1;   /* 0x24 */
    u32 len1;   /* 0x28 */
} UnkSub_020ddcb0;

typedef struct UnkStruct_020ddcb0 {
    u8 pad000[0xc];
    u32 active : 1;         /* 0x00c */
    u32 rest : 31;
    u8 pad010[0xa30 - 0x10];
    UnkSub_020ddcb0 sub;    /* 0xa30 */
    u8 pada5c[0xa74 - 0xa5c];
    void *fa74;             /* 0xa74 */
} UnkStruct_020ddcb0;

typedef struct UnkMgr_020ddcb0 {
    u8 pad00[0x14];
    u32 flags;  /* 0x14 */
} UnkMgr_020ddcb0;

extern u8 data_02113d10[];
UnkMgr_020ddcb0 *func_020cabbc(void *a, u32 b);
void func_020cc2dc(UnkMgr_020ddcb0 *m);
void func_020cc334(UnkMgr_020ddcb0 *m, void *cb, s32 c);
void func_020cc294(UnkMgr_020ddcb0 *m, void *p, u32 a, u32 b, u32 c, u32 d, void *cb, u32 e);
void func_020cb724(u32 idx, void *buf, u32 len);
void func_020ddbf8(void);
void func_020ddc84(void);
void func_020ddba4(void);

#pragma thumb on

static inline UnkSub_020ddcb0 *GetSub_020ddcb0(UnkStruct_020ddcb0 *o) {
    return o->active ? &o->sub : NULL;
}

static inline BOOL IsBusy_020ddcb0(UnkMgr_020ddcb0 *m) {
    return (BOOL)((m->flags & 2) ? 1 : 0);
}

void func_020ddcb0(UnkStruct_020ddcb0 *p) {
    UnkSub_020ddcb0 *s = GetSub_020ddcb0(p);
    if (s != NULL) {
        UnkMgr_020ddcb0 *m = func_020cabbc(data_02113d10, 3);
        if (IsBusy_020ddcb0(m)) {
            func_020cc2dc(m);
        }
        func_020cc334(m, func_020ddbf8, -1);
        p->fa74 = func_020ddc84;
        func_020cc294(m, p, s->f0c, s->f10, s->f14, s->f18, func_020ddba4, 0);
        func_020cb724(0, s->buf + s->off0, s->len0);
        func_020cb724(1, s->buf + s->off1, s->len1);
    }
}

#pragma thumb reset
