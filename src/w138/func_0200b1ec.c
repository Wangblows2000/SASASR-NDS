// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Obj_0200b1ec {
    virtual void v0();
    virtual void v1();
    virtual void Show();
    virtual void Hide();
    u8 pad4[0xc];
    fx32 x;
    fx32 y;
    fx32 sx;
    fx32 sy;
};

typedef struct Pos_0200b1ec {
    fx32 x;
    fx32 y;
} Pos_0200b1ec;

typedef struct Self_0200b1ec {
    void *vtbl;
    u8 pad4[3];
    u8 f7;
    u8 f8;
    u8 pad9[3];
    Pos_0200b1ec pos[4];
    Obj_0200b1ec *objs[4];
    fx32 f3c;
} Self_0200b1ec;

extern "C" {
extern u8 *data_027e006c;
extern s16 data_020fe5b8[];

BOOL func_0202b890(u8 *player);
fx32 func_020ce1a4(fx32 a, fx32 b);

#pragma thumb on

static inline void SetPos_0200b1ec(Obj_0200b1ec *o, fx32 x, fx32 y)
{
    o->x = x;
    o->y = y;
}

static inline void SetScale_0200b1ec(Obj_0200b1ec *o, fx32 x, fx32 y)
{
    o->sx = x;
    o->sy = y;
}

void func_0200b1ec(Self_0200b1ec *self, u8 *player)
{
    s32 i;

    if (*(s32 *)(player + 0x964) > 0 && func_0202b890(player) && *(s32 *)(*(u8 **)(data_027e006c + 0x48) + 0x20) == 0) {
        if (!self->f8) {
            for (i = 0; i < 4; i++) {
                if (self->objs[i]) {
                    Obj_0200b1ec *o;
                    self->pos[i].x = (fx32)((i * 128) > 0 ? i * 128 * 4096 + 0.5f : i * 128 * 4096 - 0.5f) - 0x80000;
                    self->pos[i].y = 0x30000;
                    o = self->objs[i];
                    o->x = self->pos[i].x;
                    o->y = 0x30000;
                }
            }
            self->f3c = 0;
            for (i = 0; i < 4; i++) {
                if (self->objs[i]) {
                    self->objs[i]->Show();
                }
            }
            self->f7 = 1;
            self->f8 = 1;
        }
    } else if (self->f8) {
        for (i = 0; i < 4; i++) {
            if (self->objs[i]) {
                self->objs[i]->Hide();
            }
        }
        self->f7 = 0;
        self->f8 = 0;
    }
    if (self->f8) {
        for (i = 0; i < 4; i++) {
            if (self->objs[i]) {
                self->pos[i].x += 0x800;
                if (self->pos[i].x >= 0x100000) {
                    self->pos[i].x -= 0x180000;
                }
                self->pos[(u32)i].y = func_020ce1a4(data_020fe5b8[((u16)(*(s32 *)(player + 0x964) << 8) >> 4) * 2 + 1], 0x10000) + 0x30000;
                SetPos_0200b1ec(self->objs[(u32)i], self->pos[(u32)i].x, self->pos[(u32)i].y);
                SetScale_0200b1ec(self->objs[(u32)i], 0x2000, 0x2000);
            }
        }
        if (*(s32 *)(player + 0x964) < 12) {
            if (self->f3c >= 0x1000) {
                self->f3c -= 0x1000;
            }
        } else {
            if (self->f3c < 0xc000) {
                self->f3c += 0x1000;
            }
        }
    }
}

#pragma thumb reset
}
