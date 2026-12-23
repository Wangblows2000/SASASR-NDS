// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>
#define sProjectileTuning data_02104a24_w121
#include "w121/fx0201.h"
#undef sProjectileTuning

/* const array of plain words (not W121Data, whose Key member has a constructor):
   only then does the compiler treat the tuning table as read-only and let its
   loads move above stores to address-taken locals. */
extern "C" const s32 sProjectileTuning[];

#define TUNE_F48 (sProjectileTuning[0x48 / 4])
#define TUNE_F4C (sProjectileTuning[0x4c / 4])
#define TUNE_F50 (sProjectileTuning[0x50 / 4])

#pragma thumb on

static inline void ScaleIn_0201dd44(s32 *v, fx32 s)
{
    v[0] = W121_FxMul(v[0], s);
    v[1] = W121_FxMul(v[1], s);
    v[2] = W121_FxMul(v[2], s);
}

void Projectile_UpdateBullet(W121Fx *o)
{
    W121Vec d;
    W121Vec prev;
    W121Hit hit;
    W121Vec n;
    W121Vec start;
    W121Vec dir;
    W121Vec a;
    W121Vec b;
    W121Vec refl;
    W121Vec a2;
    W121Vec c;
    W121Vec negn;
    W121Vec e;
    W121Vec addtmp;
    W121Vec t;
    W121Vec subtmp;
    W121Vec negb;
    W121Vec subtmp2;
    W121Vec subtmp3;
    W121Vec p;
    W121Vec negc;
    W121Vec d2;
    W121Vec t2;
    fx32 s;

    {
        W121Mtx *mp = &o->f10;
        W121Vec *row = &mp->r[2];
        W121_Scale((s32 *)&d, row, o->f84);
    }
    prev = o->f4;
    o->f4.x += d.x;
    o->f4.y += d.y;
    o->f4.z += d.z;
    {
        W121Mtx *mp = &o->f10;
        W121Vec *row = &mp->r[1];
        n = *row;
    }
    W121_Neg((s32 *)&negn, &n);
    n = negn;
    W121_Scale((s32 *)&e, &n, TUNE_F50);
    W121_Sub((s32 *)&start, &o->f4, &e);
    if (Track_Raycast(gTrack, &start, &n, 1, &hit, 0x14000) && hit.fc < 0x14000) {
        o->f88 = 0;
        W121_Scale((s32 *)&t, &hit.nrm, TUNE_F4C);
        W121_Add((s32 *)&addtmp, &hit.pos, &t);
        o->f4 = addtmp;
        W121_Sub((s32 *)&subtmp, &o->f4, &prev);
        dir = subtmp;
        VEC_Normalize(&dir, &dir);
        VEC_CrossProduct(&dir, &hit.nrm, &a);
        VEC_CrossProduct(&a, &hit.nrm, &b);
        o->f10.r[0] = a;
        o->f10.r[1] = hit.nrm;
        W121_Neg((s32 *)&negb, &b);
        o->f10.r[2] = negb;
    } else {
        o->f88 += o->f8c;
        W121_Sub((s32 *)&subtmp2, &o->f4, &prev);
        dir = subtmp2;
        VEC_Normalize(&dir, &dir);
    }
    if (o->fcc == 0) {
        if (Track_Raycast(gTrack, &prev, &dir, 6, &hit, 0x14000)) {
            W121_Sub((s32 *)&subtmp3, &o->f4, &prev);
            if (hit.fc <= VEC_Mag(&subtmp3) + 0x3000) {
                o->f4 = hit.pos;
                if (hit.f1c == 4) {
                    W121_Spawn(o, 0x22);
                    p = o->f4;
                    AudioManager_PlayEffect3D(gAudioManager, 0x52f663f9, &p);
                    o->Start(0);
                } else {
                    s = FX_Mul(0x2000, VEC_DotProduct(&dir, &hit.nrm));
                    t2 = hit.nrm;
                    ScaleIn_0201dd44((s32 *)&t2, s);
                    W121_Sub((s32 *)&refl, &dir, &t2);
                    VEC_Normalize(&refl, &refl);
                    {
                        W121Mtx *mp = &o->f10;
                        W121Vec *row = &mp->r[1];
                        c = *row;
                    }
                    VEC_CrossProduct(&refl, &c, &a2);
                    VEC_CrossProduct(&refl, &a2, &c);
                    o->f10.r[0] = a2;
                    W121_Neg((s32 *)&negc, &c);
                    o->f10.r[1] = negc;
                    o->f10.r[2] = refl;
                    o->fcc = 0;
                }
            }
        }
    } else {
        o->fcc--;
    }
    if (o->f88 > TUNE_F48) {
        W121_Scale((s32 *)&d2, &n, o->f88);
        o->f4.x += d2.x;
        o->f4.y += d2.y;
        o->f4.z += d2.z;
    }
}
#pragma thumb reset
