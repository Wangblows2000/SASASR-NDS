// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/mgr1f.h>
#include <w1/handle.h>

struct UnkStruct_02104b00 { s32 id; u8 pad4[0x20]; UnkStruct_Handle4 f24; };
extern "C" {
extern UnkStruct_02104b00 sProjectileTypes[];
extern char data_02104ef0[];
extern char data_02104e48[];
extern void *data_027e0060;
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
UnkClass_Unit1f *EntityManager_CreateEntity(void *g, UnkStruct_Handle4 h, UnkStruct_Handle4 n, int b);
void *ModelAnim_Load(UnkStruct_Handle4 a, UnkStruct_Handle4 b, UnkStruct_Handle4 c, u32 d);
}

static inline UnkStruct_Handle4 Hash(const char *s) {
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, s);
    return h;
}

static inline UnkStruct_Handle4 None(void) {
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

#pragma thumb on
extern "C" UnkStruct_Mgr1f *ProjectilePool_ctor(UnkStruct_Mgr1f *p) {
    int i;
    int j;
    for (i = 0; i < 12; i++) {
        p->units[i] = EntityManager_CreateEntity(data_027e0060, Hash(data_02104ef0), None(), 0);
        p->units[i]->v14(0);
    }
    for (j = 0; j < 0x15; j++) {
        p->res[j] = 0;
        if (sProjectileTypes[j].f24.v != -1) {
            p->res[j] = ModelAnim_Load(Hash(data_02104e48), sProjectileTypes[j].f24, None(), 1);
        }
    }
    return p;
}
#pragma thumb reset
