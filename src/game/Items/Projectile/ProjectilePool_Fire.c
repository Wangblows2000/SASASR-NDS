// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/mgr1f.h>
struct UnkStruct_0201f328_a { u8 pad0[0xc58]; u8 bc58; };
extern "C" void Projectile_Explode(UnkClass_Unit1f *u, int v);
extern "C" void Projectile_Launch(UnkClass_Unit1f *u, UnkStruct_0201f328_a *a, int type, u16 x, u32 s0, u8 s1, u8 s2, u32 s3);
extern "C" void Projectile_InitModel(UnkClass_Unit1f *u);

#pragma thumb on
extern "C" UnkClass_Unit1f *ProjectilePool_Fire(UnkStruct_Mgr1f *p, UnkStruct_0201f328_a *a, int type, int x, u32 s0, u8 s1, u32 s3) {
    int i;
    UnkClass_Unit1f *u;
    if (type == 0x13) {
        for (i = 0; i < 12; i++) {
            u = p->units[i];
            if (u->b49 && u->fa0 == 9 && u->f50 == (s32)a) {
                Projectile_Explode(u, 1);
                p->units[i]->v14(0);
            }
        }
        return 0;
    }
    for (i = 0; i < 12; i++) {
        u = p->units[i];
        if (!u->b49) {
            Projectile_Launch(u, a, type, x, s0, s1, a->bc58, s3);
            Projectile_InitModel(u);
            u->v14(1);
            return u;
        }
    }
    return 0;
}
#pragma thumb reset
