/* w79: state-history packets (NetController_AddPredictedState/0201b5f0/0201b884). C++-safe. */
#ifndef W79_PKT_H
#define W79_PKT_H

#include <nitro/types.h>

typedef struct { fx32 x, y, z; } Vec_w79;
typedef struct { fx32 x, y, z, w; } Quat_w79;

typedef struct {
    u32 a0 : 5;
    u32 a5 : 6;
    u32 a11 : 2;
    u32 a13 : 5;
    u32 a18 : 2;
    u32 a20 : 2;
    u32 a22 : 2;
    u32 a24 : 5;
    u32 a29 : 1;
    u32 a30 : 1;
    u32 a31 : 1;
} RecA_w79;

typedef struct {
    u32 b0 : 9;
    u32 b9 : 1;
    u32 b10 : 1;
    u32 b11 : 1;
    u32 b12 : 1;
    u32 b13 : 1;
    u32 b14 : 1;
    u32 b15 : 17;
} RecB_w79;

/* wire record (packet body) */
typedef struct {
    s32 time;
    Vec_w79 pos;   /* 0x04 */
    Vec_w79 vel;   /* 0x10 */
    Vec_w79 rot;   /* 0x1c */
    u16 q[6];      /* 0x28 packed quaternion */
    RecA_w79 fa;   /* 0x34 */
    RecB_w79 fb;   /* 0x38 */
} Rec_w79;

typedef struct {
    u32 hdr;
    Rec_w79 r;
    u32 pad;
} Pkt_w79;

/* unpacked state */
typedef struct {
    Vec_w79 pos;
    Vec_w79 vel;
    Vec_w79 rot;
    Quat_w79 q;    /* 0x24 */
    u32 b0 : 1;    /* 0x34 */
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 f8 : 5;
    u32 f13 : 6;
    u32 f19 : 2;
    u32 f21 : 2;
    u32 f23 : 2;
    u32 f25 : 2;
    u32 f27 : 5;
    u32 g0 : 9;    /* 0x38 */
    u32 g9 : 23;
} State_w79;

typedef struct {
    s32 time;
    u32 flag : 1;
    u32 flag_hi : 31;
    State_w79 st;  /* 0x08 */
} Ent_w79;

typedef struct {
    u8 pad0[4];
    Vec_w79 pos;          /* 0x004 */
    Vec_w79 f10;          /* 0x010 */
    u8 pad1c[0x120 - 0x1c];
    u8 f120;
    u8 pad121[0x874 - 0x121];
    s32 f874;
    s32 f878;
    u8 pad87c[0x894 - 0x87c];
    u8 f894[3];
    u8 pad897[0x938 - 0x897];
    s32 f938;
    u8 pad93c[0xa60 - 0x93c];
    Vec_w79 fa60;
    Vec_w79 fa6c;
    u8 pada78[0xba0 - 0xa78];
    s32 fba0;
} Racer_w79;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
} Sub8c0_w79;

typedef struct {
    u8 pad0[4];
    Racer_w79 *racer;
    u8 pad8[0x83c - 8];
    Ent_w79 *ents[30];    /* 0x83c, newest last */
    s32 f8b4;
    s32 f8b8;
    u8 pad8bc[4];
    Sub8c0_w79 *f8c0;
} Hist_w79;

#endif
