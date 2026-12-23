#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } Key_0203485c;
typedef struct { u8 pad[0x138]; s32 f138; s32 f13c; } UnkObj_0203485c;
extern Key_0203485c data_021071ac[];
extern Key_0203485c kTrapHashMonkeyBall[];

void Trap_SetEnumProperty(UnkObj_0203485c *o, Key_0203485c a, Key_0203485c b) {
    if (a.v == data_021071ac[7].v) {
        if (b.v == data_021071ac[0x11].v) {
            o->f138 = 1;
        } else if (b.v == data_021071ac[0x6].v) {
            o->f138 = 0;
        } else if (b.v == data_021071ac[0x8].v) {
            o->f138 = 2;
        } else if (b.v == data_021071ac[0x19].v) {
            o->f138 = 3;
        }
    } else if (a.v == data_021071ac[0x1f].v) {
        if (b.v == data_021071ac[0x1e].v) {
            o->f13c = 0;
        } else if (b.v == data_021071ac[0x1d].v) {
            o->f13c = 1;
        } else if (b.v == data_021071ac[0x1c].v) {
            o->f13c = 2;
        } else if (b.v == data_021071ac[0x1b].v) {
            o->f13c = 3;
        } else if (b.v == data_021071ac[0x19].v) {
            o->f13c = 4;
        } else if (b.v == data_021071ac[0x1a].v) {
            o->f13c = 5;
        } else if (b.v == data_021071ac[0x18].v) {
            o->f13c = 6;
        } else if (b.v == data_021071ac[0x17].v) {
            o->f13c = 7;
        } else if (b.v == data_021071ac[0x16].v) {
            o->f13c = 8;
        } else if (b.v == data_021071ac[0x13].v) {
            o->f13c = 9;
        } else if (b.v == data_021071ac[0x3].v) {
            o->f13c = 10;
        } else if (b.v == data_021071ac[0x14].v) {
            o->f13c = 11;
        } else if (b.v == data_021071ac[0x4].v) {
            o->f13c = 12;
        } else if (b.v == data_021071ac[0x1].v) {
            o->f13c = 13;
        } else if (b.v == kTrapHashMonkeyBall[0x7].v) {
            o->f13c = 14;
        } else if (b.v == kTrapHashMonkeyBall[0x5].v) {
            o->f13c = 15;
        } else if (b.v == kTrapHashMonkeyBall[0x3].v) {
            o->f13c = 16;
        } else if (b.v == kTrapHashMonkeyBall[0x2].v) {
            o->f13c = 17;
        } else if (b.v == kTrapHashMonkeyBall[0x1].v) {
            o->f13c = 18;
        } else if (b.v == kTrapHashMonkeyBall[0x0].v) {
            o->f13c = 19;
        } else if (b.v == data_021071ac[0xe].v) {
            o->f13c = 20;
        } else if (b.v == data_021071ac[0xd].v) {
            o->f13c = 21;
        }
    }
}
#pragma thumb reset
