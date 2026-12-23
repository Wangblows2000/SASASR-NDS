#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_02049a00;
typedef struct { u32 f0; u32 f4; } UnkEnt_02049a00;
typedef struct { u8 pad[0x10]; void *f10; } UnkSub_02049a00;
typedef struct {
    u8 pad[0xa8];
    UnkSub_02049a00 *fa8;
    s32 fac;
    u32 fb0;
    UnkEnt_02049a00 **fb4;
    u32 fb8;
} UnkStruct_02049a00;
u32 NameHash_FromString(UnkHash_02049a00 *h, const char *s);
void AnimPlayer_SetDefault(void *, UnkEnt_02049a00 *, s32, s32);
void FrontEndModel_SetDefaultAnim(UnkStruct_02049a00 *o, const char *name) {
    UnkHash_02049a00 h;
    UnkEnt_02049a00 *found;
    s32 i;
    u32 key;
    if (o->fa8 != NULL && o->fa8->f10 != NULL) {
        h.v = NameHash_FromString(&h, name);
        key = o->fb8 + h.v;
        found = NULL;
        for (i = 0; i < o->fac; i++) {
            UnkEnt_02049a00 *e = o->fb4[i];
            if (e->f4 == key) {
                found = e;
            }
        }
        if (found != NULL) {
            AnimPlayer_SetDefault(o->fa8->f10, found, 0x1000, 0);
        }
    }
}
#pragma thumb reset
