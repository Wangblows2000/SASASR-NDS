// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Model_0200b9d0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void SetMode(s32);
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad18[0x30 - 0x18];
    s32 f30;
};

struct Obj_0200b9d0 {
    void *vt;
    u8 pad4[3];
    u8 f7;
    s32 f8;
    u32 fc;
    s32 f10;
    s32 f14;
    Model_0200b9d0 *f18;
    Model_0200b9d0 *parts[8];
};

extern "C" {

extern char data_02103954[];
extern u8 kTimeDisplayGlyphWidths[];

void OS_SPrintf(char *, const char *, ...);
void Sprite_SetCell(Model_0200b9d0 *, s32);
void HudTimeDisplay_Update(Obj_0200b9d0 *o, u8 *p);

}

static inline void SetPos_0200b9d0(Model_0200b9d0 *m, s32 x, s32 y)
{
    m->f10 = x;
    m->f14 = y;
}

#pragma thumb on

void HudTimeDisplay_Update(Obj_0200b9d0 *o, u8 *p)
{
    char buf[0xc];
    s32 digits[8];
    u32 t;
    s32 i;
    s32 j;
    s32 x;

    if (!o->f7) {
        return;
    }
    t = 0;
    switch (o->f8) {
    case 0:
        t = *(u32 *)(p + 0xa98);
        break;
    case 1:
        t = *(u32 *)(p + 0xaa8);
        break;
    case 2:
        t = *(u32 *)(p + 0xaa0);
        break;
    }
    if (t == (u32)-1) {
        t = 0;
    }
    if (o->fc == t) {
        return;
    }
    if (t > 0x57030) {
        t = 0x57030;
    }
    o->fc = t;
    OS_SPrintf(buf, data_02103954, t / 3600, (t % 3600) / 60, (t % 60) * 100 / 6);
    for (i = 7; i >= 0; i--) {
        if (buf[i] == ':') {
            digits[i] = 11;
        } else {
            digits[i] = buf[i] - '0';
        }
    }
    for (i = 0; i < 8; i++) {
        Sprite_SetCell(o->parts[i], digits[i]);
        o->parts[i]->SetMode(digits[i]);
    }
    x = o->f10;
    for (j = 0; j < 8; j++) {
        SetPos_0200b9d0(o->parts[j], x, o->f14);
        x += kTimeDisplayGlyphWidths[o->parts[j]->f30] << 12;
    }
}

#pragma thumb reset
