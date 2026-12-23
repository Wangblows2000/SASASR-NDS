#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204998c;
typedef struct { u32 f0; u32 f4; } UnkEnt_0204998c;
typedef struct { u8 pad[0x10]; void *f10; } UnkSub_0204998c;
typedef struct {
    u8 pad[0xa8];
    UnkSub_0204998c *fa8;
    s32 fac;
    u32 fb0;
    UnkEnt_0204998c **fb4;
    u32 fb8;
} UnkStruct_0204998c;
u32 NameHash_FromString(UnkHash_0204998c *h, const char *s);
void AnimPlayer_Play(void *, UnkEnt_0204998c *, BOOL, s32, s32, s32);
void FrontEndModel_PlayAnim(UnkStruct_0204998c *o, const char *name, u8 flag) {
    UnkHash_0204998c h;
    UnkEnt_0204998c *found;
    s32 i;
    u32 key;
    if (o->fa8 != NULL && o->fa8->f10 != NULL) {
        h.v = NameHash_FromString(&h, name);
        key = o->fb8 + h.v;
        found = NULL;
        for (i = 0; i < o->fac; i++) {
            UnkEnt_0204998c *e = o->fb4[i];
            if (e->f4 == key) {
                found = e;
            }
        }
        if (found != NULL) {
            AnimPlayer_Play(o->fa8->f10, found, flag != 0, 0x1000, 8, 0);
        }
    }
}
#pragma thumb reset
