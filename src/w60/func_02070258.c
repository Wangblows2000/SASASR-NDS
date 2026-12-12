#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fe0ec[];
extern u8 data_020fe0f4[];
extern u32 data_020fab40[];
void *func_0206f1cc(s32 mask);
u64 func_020d7dd8(void);
u32 func_020b5468(void);
void func_020b50a8(void *a, void *b, u32 c);

typedef struct {
    u8 pad0[4];
    u8 f4[8];      /* 0x04 */
    u8 fc[0x2a];   /* 0x0c */
    u16 f36;       /* 0x36 */
    u8 pad38[0xc0 - 0x38];
} W60Ent_02070258;

typedef struct {
    u8 lo[3];
    u8 b0 : 7;
    u8 flag : 1;
} W60Flag_02070258;

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
    u8 type;
    u8 unk2;
    u8 len;
    u8 data[0x20];
} W60Slot_02070258;

typedef struct {
    u8 pad0[0x300];
    W60Slot_02070258 slot[9];        /* 0x300 */
    W60Flag_02070258 flags[11];      /* 0x444 */
    W60Ent_02070258 ent[11];       /* 0x470 */
    u64 tick;                        /* 0xcb0 */
    u8 padcb8[0xd0f - 0xcb8];
    u8 idx;                          /* 0xd0f */
    u8 padd10;
    s8 sel;                          /* 0xd11 */
} W60Blk10_02070258;

void func_02070258(s32 mode) {
    W60Blk10_02070258 *o = (W60Blk10_02070258 *)func_0206f1cc(0x10);

    switch (mode) {
    case 3:
        o->tick = func_020d7dd8();
        func_020b50a8(data_020fe0ec, data_020fe0f4, (0x10 << 17) | data_020fab40[o->sel]);
        break;
    case 4: {
        BOOL ok = TRUE;
        u16 bit = 1 << (o->ent[o->idx].f36 - 1);
        if (!(func_020b5468() & bit)) {
            ok = FALSE;
        }
        if (ok == TRUE) {
            o->tick = func_020d7dd8();
            func_020b50a8(o->ent[o->idx].f4, o->ent[o->idx].fc, (u16)(0x300000 | (o->ent[o->idx].f36 - 1)));
        } else {
            o->flags[o->idx].flag = 1;
        }
        break;
    }
    case 5:
        o->tick = func_020d7dd8();
        func_020b50a8(data_020fe0ec, o->slot[o->idx].data, 0x300000 | data_020fab40[o->sel]);
        break;
    }
}

#pragma thumb reset
