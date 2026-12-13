#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02113a38 {
    u32 unk0;
    u32 palOverride;
} UnkStruct_02113a38;

typedef struct UnkStruct_0212513c {
    u32 unk0;
    u32 flag;
    void *rnd;
    u32 idx;
} UnkStruct_0212513c;

typedef struct UnkStruct_020c260c {
    u8 pad0[0x30];
    void *cell;
    u32 unk34;
    u32 pal;
    u32 unk3c;
    s32 sx;
    s32 sy;
    s16 x;
    s16 y;
    u16 rot;
    u16 flags;
} UnkStruct_020c260c;

extern UnkStruct_02113a38 data_02113a38;
extern UnkStruct_0212513c data_0212513c;
extern s16 data_020fe5b8[];
void func_020c2338(void *cell);
void func_020c2908(void);
BOOL func_020c4324(void *rnd);
BOOL func_020c4330(void *rnd);
void func_020c2a80(s32 x, s32 y, s32 z);
void func_020c2c20(s32 s, s32 c);
void func_020c2b58(s32 x, s32 y, s32 z);
void func_020c2a4c(u32 p);

static inline u32 HasPal(UnkStruct_020c260c *o) { return o->pal != 0xffffffff; }

static inline void DrawCell(UnkStruct_020c260c *o, void *cell) {
    if (HasPal(o)) {
        data_02113a38.palOverride = o->pal;
        func_020c2338(cell);
        data_02113a38.palOverride = 0xffffffff;
    } else {
        func_020c2338(cell);
    }
}

void func_020c260c(UnkStruct_020c260c *o) {
    void *cell = o->cell;
    if (o->flags == 0) {
        DrawCell(o, cell);
        return;
    }
    func_020c2908();
    if (o->flags & 8) {
        s32 x;
        s32 y;
        y = o->y;
        x = o->x;
        if (func_020c4324(data_0212513c.rnd)) {
            x = -x;
        }
        if (func_020c4330(data_0212513c.rnd)) {
            y = -y;
        }
        func_020c2a80(x << 12, y << 12, 0);
    }
    if (o->flags & 4) {
        func_020c2c20(data_020fe5b8[(o->rot >> 4) * 2], data_020fe5b8[(o->rot >> 4) * 2 + 1]);
    }
    if (o->flags & 2) {
        func_020c2b58(o->sx, o->sy, 0x1000);
    }
    DrawCell(o, cell);
    func_020c2a4c(1);
}

#pragma thumb reset
