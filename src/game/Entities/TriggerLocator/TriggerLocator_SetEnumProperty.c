#include <nitro/types.h>

typedef struct { u32 v; } Hash_020363ac;

typedef struct {
    Hash_020363ac h[12];
} Tab_020363ac;

typedef struct {
    u8 pad0[0x50];
    s32 f50;
} UnkStruct_020363ac;

extern Tab_020363ac kTriggerHashP4Start;

#pragma thumb on

void TriggerLocator_SetEnumProperty(UnkStruct_020363ac *p, Hash_020363ac a, Hash_020363ac b)
{
    if (a.v != kTriggerHashP4Start.h[11].v)
        return;
    if (b.v == kTriggerHashP4Start.h[10].v) {
        p->f50 = 0;
    } else if (b.v == kTriggerHashP4Start.h[9].v) {
        p->f50 = 1;
    } else if (b.v == kTriggerHashP4Start.h[8].v) {
        p->f50 = 2;
    } else if (b.v == kTriggerHashP4Start.h[7].v) {
        p->f50 = 3;
    } else if (b.v == kTriggerHashP4Start.h[4].v) {
        p->f50 = 6;
    } else if (b.v == kTriggerHashP4Start.h[6].v) {
        p->f50 = 5;
    } else if (b.v == kTriggerHashP4Start.h[5].v) {
        p->f50 = 4;
    } else if (b.v == kTriggerHashP4Start.h[3].v) {
        p->f50 = 7;
    } else if (b.v == kTriggerHashP4Start.h[2].v) {
        p->f50 = 8;
    } else if (b.v == kTriggerHashP4Start.h[1].v) {
        p->f50 = 9;
    } else if (b.v == kTriggerHashP4Start.h[0].v) {
        p->f50 = 10;
    }
}

#pragma thumb reset
