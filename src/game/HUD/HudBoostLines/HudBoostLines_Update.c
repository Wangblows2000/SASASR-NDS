// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Part_0200a83c {
    virtual void v0();
    virtual void v1();
    virtual void Show();
    virtual void Hide();
};

struct Obj_0200a83c {
    u8 pad0[7];
    u8 f7;
    u8 f8;
    u8 pad9[0x2c - 9];
    Part_0200a83c *parts[4];
    s32 f3c;
    s32 f40;
};

struct Sub_0200a83c {
    u8 pad0[0x20];
    s32 f20;
};

struct G_0200a83c {
    u8 pad0[0x48];
    Sub_0200a83c *f48;
};

extern "C" {
extern G_0200a83c *gRace;
BOOL Racer_IsCameraTarget(u8 *p);
void HudBoostLines_Randomize(Obj_0200a83c *o);
void HudBoostLines_Update(Obj_0200a83c *o, u8 *p);
}

static inline BOOL IsMode_0200a83c(u8 *p)
{
    BOOL r = TRUE;
    s32 m = *(s32 *)(p + 0x814);
    if (m != 2 && m != 1) {
        r = FALSE;
    }
    return r;
}

#pragma thumb on

void HudBoostLines_Update(Obj_0200a83c *o, u8 *p)
{
    s32 i;

    if ((IsMode_0200a83c(p) || *(s32 *)(p + 0x938) == 0x14) && Racer_IsCameraTarget(p) &&
        gRace->f48->f20 == 0 && *(s32 *)(p + 0x964) <= 0) {
        if (!o->f8) {
            HudBoostLines_Randomize(o);
            for (i = 0; i < 4; i++) {
                if (o->parts[i] != 0) {
                    o->parts[i]->Show();
                }
            }
            o->f7 = 1;
            o->f8 = 1;
        }
        if (o->f3c < o->f40) {
            o->f3c += 0x1000;
        }
    } else if (o->f3c >= 0x1000 && *(s32 *)(p + 0x964) <= 0) {
        o->f3c -= 0x1000;
    } else if (o->f8) {
        for (i = 0; i < 4; i++) {
            if (o->parts[i] != 0) {
                o->parts[i]->Hide();
            }
        }
        o->f7 = 0;
        o->f8 = 0;
        o->f3c = 0;
    }
    if (o->f8) {
        HudBoostLines_Randomize(o);
    }
}

#pragma thumb reset
