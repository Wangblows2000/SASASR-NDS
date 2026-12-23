// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

extern u8 data_027e018c[];

typedef struct UnkObj_0200e258 {
    void (**vt)();
} UnkObj_0200e258;

typedef struct {
    void *vt;
    u8 pad4[0xc];
    UnkObj_0200e258 *f10;
} UnkStruct_0200e258;

s32 LoadingScreen_IsActive(UnkStruct_0200e258 *p);
s32 NetManager_GetLinkType(void *);
s32 NetManager_GetLinkLevel(void *);
void Sprite_Draw(void *);

void SignalStrengthIcon_Draw(UnkStruct_0200e258 *p) {
    s32 v;
    if (LoadingScreen_IsActive(p) != 0) {
        return;
    }
    if (NetManager_GetLinkType(*(void **)data_027e018c) != 0) {
        v = NetManager_GetLinkLevel(*(void **)data_027e018c);
        if (p->f10 != NULL) {
            p->f10->vt[6](p->f10, v);
            Sprite_Draw(p->f10);
        }
    }
}

#pragma thumb reset
