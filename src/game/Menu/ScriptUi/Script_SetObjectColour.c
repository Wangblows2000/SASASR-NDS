#include <nitro/types.h>

typedef struct {
    u32 id;
    float a;
    float b;
    float c;
    float d;
} UnkPkt_02055c9c;

typedef struct {
    u8 pad0[0xc];
    UnkPkt_02055c9c *pkt;
    s32 mode;
} UnkArg_02055c9c;

typedef struct {
    u8 pad0[8];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UnkObj_02055c9c;

extern u8 gUiSceneManager[];
void UiSceneManager_SetAnimOverrides(void *, u32, s32);
UnkObj_02055c9c *UiSceneManager_EditTransform(void *, u32);

#pragma thumb on
void Script_SetObjectColour(void *unused, UnkArg_02055c9c *arg)
{
    UnkObj_02055c9c *o;
    if (arg->mode == 5) {
        UiSceneManager_SetAnimOverrides(gUiSceneManager, arg->pkt->id, 0xf0);
        o = UiSceneManager_EditTransform(gUiSceneManager, arg->pkt->id);
        if (o == NULL) {
            return;
        }
        o->a = (u8)(255.0f * arg->pkt->a);
        o->r = (u8)(255.0f * arg->pkt->b);
        o->g = (u8)(255.0f * arg->pkt->c);
        o->b = (u8)(255.0f * arg->pkt->d);
    } else if (arg->mode == 4) {
        UiSceneManager_SetAnimOverrides(gUiSceneManager, arg->pkt->id, 0x70);
        o = UiSceneManager_EditTransform(gUiSceneManager, arg->pkt->id);
        if (o == NULL) {
            return;
        }
        o->r = (u8)(255.0f * arg->pkt->a);
        o->g = (u8)(255.0f * arg->pkt->b);
        o->b = (u8)(255.0f * arg->pkt->c);
    }
}
#pragma thumb reset
