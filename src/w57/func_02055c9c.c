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

extern u8 data_02118c0c[];
void func_02064c94(void *, u32, s32);
UnkObj_02055c9c *func_02064bcc(void *, u32);

#pragma thumb on
void func_02055c9c(void *unused, UnkArg_02055c9c *arg)
{
    UnkObj_02055c9c *o;
    if (arg->mode == 5) {
        func_02064c94(data_02118c0c, arg->pkt->id, 0xf0);
        o = func_02064bcc(data_02118c0c, arg->pkt->id);
        if (o == NULL) {
            return;
        }
        o->a = (u8)(255.0f * arg->pkt->a);
        o->r = (u8)(255.0f * arg->pkt->b);
        o->g = (u8)(255.0f * arg->pkt->c);
        o->b = (u8)(255.0f * arg->pkt->d);
    } else if (arg->mode == 4) {
        func_02064c94(data_02118c0c, arg->pkt->id, 0x70);
        o = func_02064bcc(data_02118c0c, arg->pkt->id);
        if (o == NULL) {
            return;
        }
        o->r = (u8)(255.0f * arg->pkt->a);
        o->g = (u8)(255.0f * arg->pkt->b);
        o->b = (u8)(255.0f * arg->pkt->c);
    }
}
#pragma thumb reset
