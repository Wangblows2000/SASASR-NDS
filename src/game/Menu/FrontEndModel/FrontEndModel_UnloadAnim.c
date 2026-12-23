#include <w12/sndent.h>

#pragma thumb on

extern u32 gAssetCache;
void AssetCache_Release(u32, UnkStruct_sndent_e *);

void FrontEndModel_UnloadAnim(UnkStruct_sndent *o, const char *name) {
    UnkStruct_Handle4 h;
    u32 key;
    s32 i;
    if (o->fa8 != NULL) {
        h.v = NameHash_FromString(&h, name);
        key = o->fb8.v + h.v;
        for (i = 0; i < o->fac; i++) {
            UnkStruct_sndent_e *e = o->fb4[i];
            if (e->f4 == key) {
                if (e != NULL) {
                    AssetCache_Release(gAssetCache, e);
                }
                if (--o->fac != 0) {
                    o->fb4[i] = o->fb4[o->fac];
                }
            }
        }
    }
}

#pragma thumb reset
