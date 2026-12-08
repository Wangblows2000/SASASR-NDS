// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Item_02007a08 {
    virtual void v0();
    virtual void v1();
    virtual void Update(s32);
    virtual void Draw();
    u16 f4;
    u8 f6;
};

struct Obj_02007a08 {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[3];
    s32 f14;
    u8 pad18[0x36 - 0x18];
    u16 f36;
    u8 f38[2];
    u8 pad3a[0x40 - 0x3a];
    s32 f40;
    s32 f44;
    Item_02007a08 **f48;
    u8 f4c[0x11c - 0x4c];
    s16 f11c;
};

extern "C" {

extern void *data_027e0064;

void func_0205e118(u32, s32, s32);
void func_02007f98(void *);
void func_02007a08(Obj_02007a08 *o, s32 n);

}

#pragma thumb on

void func_02007a08(Obj_02007a08 *o, s32 n)
{
    s32 i;
    s32 j;
    Item_02007a08 *it;

    for (i = 0; i < n; i++) {
        if (o->f11c > -1) {
            o->f11c++;
            switch (*(volatile s16 *)&o->f11c) {
            case 5:
            case 50:
            case 95:
                func_0205e118(0x16a53a57, 0, 0);
                break;
            case 140:
                func_0205e118(0x1b9358e2, 0, 0);
                o->f11c = -1;
                break;
            }
        }
        if (o->f14 != 0 && data_027e0064 != NULL) {
            for (j = 0; j < o->f40; j++) {
                it = o->f48[j];
                if (it != NULL) {
                    it->Update(o->f14);
                }
            }
        }
        func_02007f98(o->f4c);
    }
    if (o->f10) {
        for (j = 0; j < o->f40; j++) {
            it = o->f48[j];
            if ((o->f36 & it->f4) && o->f38[it->f6 ? 1 : 0]) {
                it->Draw();
            }
        }
    }
}

#pragma thumb reset
