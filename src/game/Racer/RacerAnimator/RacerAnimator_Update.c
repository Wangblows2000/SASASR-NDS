#include <nitro/types.h>

typedef struct {
    u8 pad0[4];
    s32 f4;
    void *f8;
    u8 padc[4];
    s32 f10;
    u8 pad14[0x64 - 0x14];
    u8 b64;
    u8 pad65[0x98 - 0x65];
    u8 b98;
    u8 pad99[3];
    void *f9c;
} UnkE_0202e41c;

typedef struct {
    u8 pad0[0x10];
    UnkE_0202e41c *f10;
} UnkA_0202e41c;

typedef struct {
    u8 pad0[0x40];
    UnkA_0202e41c *f40;
    u8 pad44[0x120 - 0x44];
    u8 b120;
    u8 pad121[3];
    s32 f124;
    u8 pad128[0x83c - 0x128];
    s32 f83c;
    u8 pad840[0x8c4 - 0x840];
    s32 f8c4;
    s32 f8c8;
    s32 f8cc;
    u8 pad8d0[0xc4c - 0x8d0];
    UnkA_0202e41c *fc4c;
    u8 bc50;
    u8 bc51;
} UnkM_0202e41c;

typedef struct {
    s32 f0;
    void *f4;
} UnkEnt_0202e41c;

typedef struct {
    UnkEnt_0202e41c tab[32];
    UnkM_0202e41c *f100;
    s32 f104;
    s32 f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 b118;
    u8 b119;
    u8 b11a;
    u8 b11b;
} UnkO_0202e41c;

typedef struct {
    u8 pad0[0x48];
    void *f48;
} UnkG_0202e41c;

extern s32 data_021067c0;
extern void *gScreenFade;
extern u8 sSharedAnimBuffers;
extern UnkG_0202e41c *gRace;

void AnimPlayer_Play(UnkE_0202e41c *, void *, s32, s32, s32, s32);
void AnimPlayer_SetDefault(UnkE_0202e41c *, void *, s32, s32);
void AnimPlayer_PlayDefault(UnkE_0202e41c *, s32);
void Model_UpdateAnims(UnkA_0202e41c *);
void RacerAnimator_ReleaseSharedAnims(UnkO_0202e41c *);
void RacerAnimator_LoadSharedAnim(UnkO_0202e41c *, s32);
void ScreenFade_FlashWhite(void *, s32);
void Racer_SetAllStarModel(UnkM_0202e41c *, s32);
BOOL Racer_IsCameraTarget(UnkM_0202e41c *);
void CameraManager_ResetCurrent(void *);

#pragma thumb on

/* must be an enum: with an s32 id CW folds the table index into the address */
typedef enum { ANIM_0, ANIM_31 = 31 } UnkAnim_0202e41c;

#define GETA(m) ((m)->bc50 ? (m)->fc4c : (m)->f40)
#define IDLE(e) ((e)->f8 == (e)->f9c && !(e)->b64 && !(e)->b98)
#define IDLE2(e) (((e)->f8 == (e)->f9c || ((e)->f10 == 2 && (e)->f4 == 1)) && !(e)->b64 && !(e)->b98)

static inline void SetAnim(UnkO_0202e41c *o, UnkAnim_0202e41c id)
{
    if (o->tab[id].f4 == NULL) {
        id = 15;
    }
    if (o->f10c != id) {
        if (o->f104 == 0) {
            UnkM_0202e41c *m = o->f100;
            UnkE_0202e41c *e = m->f40->f10;
            if (IDLE(e)) {
                AnimPlayer_Play(GETA(m)->f10, o->tab[id].f4, 0, 0x1000, 8, 0);
                AnimPlayer_SetDefault(GETA(o->f100)->f10, o->tab[id].f4, 0x1000, 0);
                o->f108 = id;
            }
        }
        o->f10c = id;
    }
}

#define SETANIM(ID) SetAnim(o, ID);

#define FINISH() { \
    UnkM_0202e41c *m = o->f100; \
    UnkE_0202e41c *e = GETA(m)->f10; \
    if (IDLE(e)) { \
        if (GETA(m)->f10->f9c != o->tab[o->f10c].f4) { \
            AnimPlayer_Play(GETA(m)->f10, o->tab[o->f10c].f4, 0, 0x1000, 8, 0); \
            AnimPlayer_SetDefault(GETA(o->f100)->f10, o->tab[o->f10c].f4, 0x1000, 0); \
        } \
        if (o->f104 != 0) { \
            o->f104 = 0; \
            o->f108 = o->f10c; \
        } \
    } \
}

void RacerAnimator_Update(UnkO_0202e41c *o)
{
    if (o->f110 != 0) {
        s32 st;
        if (o->b11a != 0) {
            RacerAnimator_ReleaseSharedAnims(o);
            o->b11a = 0;
        }
        st = o->f114;
        if (st == 0) {
            if (o->tab[20].f4 != NULL && o->f100->b120 == 0 && o->f100->f124 > 6) {
                SETANIM(20)
            } else if (o->b11b != 0 && o->tab[16].f4 != NULL) {
                SETANIM(16)
            } else if (data_021067c0 != o->f100->f8c4 && o->tab[14].f4 != NULL) {
                SETANIM(14)
            } else {
                SETANIM(15)
            }
            FINISH()
        } else if (st == 3) {
            UnkM_0202e41c *m = o->f100;
            if (m->f83c != 7 || o->f10c != 0x1d) {
                s32 b = *(volatile s32 *)&m->f8cc; /* read first, added second */
                s32 a = m->f8c8;
                s32 s = a + b;
                if (s > 0x3d && o->tab[27].f4 != NULL) {
                    SETANIM(27)
                } else if (s < -0x3d && o->tab[28].f4 != NULL) {
                    SETANIM(28)
                } else {
                    SETANIM(25)
                }
            }
            FINISH()
        } else if (st == 1) {
            UnkE_0202e41c *e = GETA(o->f100)->f10;
            if (IDLE2(e)) {
                s32 i;
                UnkM_0202e41c *m;
                ScreenFade_FlashWhite(gScreenFade, 0x2000);
                for (i = 25; i < 32; i++) {
                    RacerAnimator_LoadSharedAnim(o, i);
                }
                if (o->f100->bc51 != 0) {
                    RacerAnimator_LoadSharedAnim(o, 0x16);
                }
                RacerAnimator_LoadSharedAnim(o, 0x17);
                sSharedAnimBuffers = 1;
                o->b118 = 1;
                m = o->f100;
                if (m->bc51 != 0) {
                    o->f114 = 2;
                    Racer_SetAllStarModel(m, 1);
                    if (o->f110 != 0 && o->tab[25].f4 != NULL) {
                        AnimPlayer_SetDefault(GETA(o->f100)->f10, o->tab[25].f4, 0x1000, 0);
                        o->f10c = 0x19;
                    }
                    if (o->f110 != 0 && o->tab[22].f4 != NULL && o->f104 <= 7) {
                        UnkM_0202e41c *m2 = o->f100;
                        UnkA_0202e41c *a = GETA(m2);
                        AnimPlayer_Play(a->f10, o->tab[22].f4, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
                        o->f104 = 7;
                        o->f108 = 0x16;
                    }
                } else {
                    o->f114 = 3;
                    AnimPlayer_PlayDefault(GETA(m)->f10, 0);
                    if (Racer_IsCameraTarget(o->f100)) {
                        CameraManager_ResetCurrent(gRace->f48);
                    }
                }
            }
        } else if (st == 2) {
            UnkE_0202e41c *e = GETA(o->f100)->f10;
            if (IDLE(e)) {
                o->f114 = 3;
                if (Racer_IsCameraTarget(o->f100)) {
                    CameraManager_ResetCurrent(gRace->f48);
                }
            }
        } else if (st == 4) {
            UnkE_0202e41c *e = GETA(o->f100)->f10;
            if (IDLE2(e)) {
                UnkM_0202e41c *m;
                ScreenFade_FlashWhite(gScreenFade, 0x2000);
                o->b11a = 1;
                m = o->f100;
                if (m->bc51 != 0) {
                    o->f114 = 5;
                    Racer_SetAllStarModel(m, 0);
                    if (o->f110 != 0 && o->tab[14].f4 != NULL) {
                        AnimPlayer_SetDefault(GETA(o->f100)->f10, o->tab[14].f4, 0x1000, 0);
                        o->f10c = 0xe;
                    }
                    if (o->f110 != 0 && o->tab[24].f4 != NULL && o->f104 <= 7) {
                        UnkM_0202e41c *m2 = o->f100;
                        UnkA_0202e41c *a = GETA(m2);
                        AnimPlayer_Play(a->f10, o->tab[24].f4, 0, 0x1000, o->f104 == 0 ? 2 : 8, 0);
                        o->f104 = 7;
                        o->f108 = 0x18;
                    }
                } else {
                    o->f114 = 0;
                    AnimPlayer_PlayDefault(GETA(m)->f10, 0);
                }
            }
        } else if (st == 5) {
            UnkE_0202e41c *e = GETA(o->f100)->f10;
            if (IDLE(e)) {
                o->f114 = 0;
            }
        }
    }
    Model_UpdateAnims(GETA(o->f100));
}

#pragma thumb reset
