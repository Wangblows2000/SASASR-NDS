// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Model_0200d674 {
    virtual void v0(); virtual void v1();
    virtual void Show(); virtual void v3(); virtual void v4();
    virtual void SetFrame(s32, s32);
    virtual void SetMode(s32);
    u8 pad4[0x30 - 4];
    s32 f30;
};

struct Obj_0200d674 {
    u8 f0;
    u32 n;
    u32 vals[6];
    u32 f20;
    s32 f24;
    Model_0200d674 *f28;
    Model_0200d674 *a[5];
    Model_0200d674 *b[5];
    Model_0200d674 *c[8];
    Model_0200d674 *d[5][8];
};

extern "C" void LapTimesPanel_Show(Obj_0200d674 *o);

#pragma thumb on

void LapTimesPanel_Show(Obj_0200d674 *o)
{
    s32 i;
    s32 j;
    s32 k;
    Model_0200d674 *m;
    s32 fr;

    o->f20 = o->vals[0];
    o->f24 = 0;
    for (i = 0; (u32)i < o->n; i++) {
        if (o->f20 > o->vals[i]) {
            o->f20 = o->vals[i];
            o->f24 = i;
        }
    }
    o->f28->Show();
    for (i = 0; i < 8; i++) {
        o->c[i]->Show();
        o->c[i]->SetMode(0);
        o->c[i]->SetFrame(o->c[i]->f30, 0);
        o->c[i]->SetMode(0);
    }
    for (j = 0; (u32)j < o->n; j++) {
        o->a[j]->Show();
        o->b[j]->Show();
        for (k = 0; k < 8; k++) {
            o->d[j][k]->Show();
            o->d[j][k]->SetMode(0);
            m = o->d[j][k];
            fr = m->f30;
            if (j == o->f24) {
                m->SetFrame(fr, 0x1000);
            } else {
                m->SetFrame(fr, 0);
                o->d[j][k]->SetMode(0);
            }
        }
    }
    o->f0 = 1;
}

#pragma thumb reset
