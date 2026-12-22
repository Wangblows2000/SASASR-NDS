// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++
#include <nitro/types.h>

struct Save_0202b428;
struct Racer_0202b428;
struct Cam_0202b428;

extern "C" {
void *func_0202072c(void *);
u32 func_0201fac0(void *, s32);
void func_0201fa34(void *, u32, u8);
Racer_0202b428 *func_02031e34(void *, s32);
void func_020150d0(Save_0202b428 *, u16 *);
void func_020132d4(Save_0202b428 *, s32);
void func_02014f5c(Save_0202b428 *, s32);
BOOL func_02015004(Save_0202b428 *, s32);
void func_02014f98(Save_0202b428 *, u32);
BOOL func_0201502c(Save_0202b428 *, s32);
void func_020104d0(Cam_0202b428 *);
void func_0202b428(Racer_0202b428 *obj, u8 a1, BOOL a2);
}

struct Save_0202b428 {
    u8 pad0[0xba];
    u16 fba;
    u8 padbc[0xbe - 0xbc];
    u16 fbe;
    u8 padc0[0xc6 - 0xc0];
    u16 fc6;
    u16 fc8;
    u16 fca;
    u16 fcc;

    s32 Total() { return fc6 + fc8 + fca + fcc; }
    void Check() { if (Total() >= 100) func_020132d4(this, 0x29); }
    void AddA() { func_020150d0(this, &fc6); Check(); }
    void AddB() { func_020150d0(this, &fc8); Check(); }
    void AddC() { func_020150d0(this, &fca); Check(); }
    void AddD() { func_020150d0(this, &fcc); Check(); }
    void AddE() { func_020150d0(this, &fbe); }
    void AddF() { func_020150d0(this, &fba); }
};

struct Racer_0202b428 {
    u8 pad0[0x69c];
    u32 f69c;
    u8 pad6a0[0x834 - 0x6a0];
    s32 f834;
    u8 pad838[4];
    s32 f83c;
    u8 pad840[0x8a4 - 0x840];
    s32 f8a4;
    u8 pad8a8[0x958 - 0x8a8];
    s32 f958;
    u8 pad95c[0x9bc - 0x95c];
    u8 f9bc;
    u8 f9bd;
    u8 f9be;
    u8 f9bf;
    u8 pad9c0[0xa78 - 0x9c0];
    u8 fa78;
    u8 pada79[0xacc - 0xa79];
    u8 facc;
    u8 facd;
    u8 padace[0xb58 - 0xace];
    s32 fb58;
};

struct G64_0202b428 {
    u8 pad0[0x174];
    Save_0202b428 save;
    u8 pad242[0xb08 - 0x174 - sizeof(Save_0202b428)];
    s32 fb08;
    u8 padb0c[0xbd8 - 0xb0c];
    u32 fbd8;
    BOOL IsTA()
    {
        switch (fb08) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        case 8: case 9: case 10: case 11: case 16:
            return FALSE;
        case 12: case 13: case 14: case 15:
            return TRUE;
        }
        return FALSE;
    }
};

struct Ent_0202b428 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[0x28 - 0x20];
};

struct Tab_0202b428 {
    s32 cur;
    s32 count;
    u8 pad8[4];
    Ent_0202b428 *tab;
};

struct Cam_0202b428 {
    u8 pad0[0x24];
    Racer_0202b428 *f24;
};

struct G6c_0202b428 {
    u8 pad0[0x48];
    Cam_0202b428 *f48;
    u8 pad4c[0x778 - 0x4c];
    s32 f778;
};

struct G7c_0202b428 {
    u8 pad0[0x34c];
    u8 f34c;
};

extern "C" {
extern G64_0202b428 *data_027e0064;
extern G6c_0202b428 *data_027e006c;
extern Tab_0202b428 *data_027e0094;
extern G7c_0202b428 *data_02114d7c;
}


#pragma optimization_level 3
#pragma thumb on

void func_0202b428(Racer_0202b428 *obj, u8 a1, BOOL a2)
{
    u32 n;
    u32 v;
    s32 i;
    s32 j;

    if (a2 == 0 && obj->f834 == 2) {
        return;
    }
    n = func_0201fac0(func_0202072c(data_02114d7c), 0);
    if (data_027e0064->IsTA()) {
        Racer_0202b428 *p = func_02031e34(data_027e006c, n);
        if (p != NULL) {
            n = p->f69c;
        } else {
            n = 0;
        }
    }
    if (obj->f69c < n) {
        v = obj->f69c + 1;
    } else if (n == obj->f69c) {
        v = 0;
    } else if (obj->f69c > n) {
        v = obj->f69c;
    }
    func_0201fa34(func_0202072c(data_02114d7c), v, a1);
    if (obj->f834 == 0) {
        switch (data_027e0064->fb08) {
        case 0:
        case 12:
        case 15:
            data_027e0064->save.AddA();
            break;
        case 1:
            data_027e0064->save.AddB();
            break;
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            data_027e0064->save.AddC();
            break;
        case 13:
        case 14:
            data_027e0064->save.AddD();
            break;
        case 16:
            break;
        }
        if ((data_027e0064->fb08 == 0 || data_027e0064->fb08 == 12) && obj->fb58 == 1 && obj->f83c == 1) {
            if (data_027e0094->tab[data_027e0094->cur].f18 == 4 && data_027e0094->tab[data_027e0094->cur].f1c == 0 && obj->f8a4 >= 4) {
                func_020132d4(&data_027e0064->save, 0x2b);
            }
        }
        if (obj->fb58 == 1) {
            if (data_027e0064->fb08 == 12 || data_027e0064->fb08 == 14 || data_027e0064->fb08 == 13) {
                if (data_02114d7c->f34c != 0) {
                    func_020132d4(&data_027e0064->save, 0x13);
                }
                data_027e0064->save.AddE();
            }
        }
        if (obj->fb58 == 1 && obj->f9bf != 0) {
            if (data_027e0064->fb08 == 0 || data_027e0064->fb08 == 12 || data_027e0064->fb08 == 2) {
                func_020132d4(&data_027e0064->save, 0x27);
            }
        }
        if (obj->fb58 == 1 && data_027e006c->f778 == 0) {
            data_027e0064->save.AddF();
            if (obj->f9be != 0) {
                func_020132d4(&data_027e0064->save, 0x26);
            }
            if (obj->f958 > 0) {
                func_020132d4(&data_027e0064->save, 0x25);
            }
            if (obj->fa78 != 0) {
                func_020132d4(&data_027e0064->save, 0x24);
            }
        }
        if ((u32)data_027e006c->f778 <= 1) {
            if (obj->f9bc == 0) {
                func_020132d4(&data_027e0064->save, 0x28);
            }
            if (obj->f83c == 14) {
                if (data_027e0094->tab[data_027e0094->cur].f18 == 2 && data_027e0094->tab[data_027e0094->cur].f1c == 1 && obj->f9bd == 0) {
                    func_020132d4(&data_027e0064->save, 0x2d);
                }
            }
        }
        if (data_027e006c->f778 == 15 || data_027e006c->f778 == 12 || (u32)data_027e006c->f778 <= 1) {
            func_02014f5c(&data_027e0064->save, obj->f83c);
            for (i = 0; i < 20; i++) {
                if (!func_02015004(&data_027e0064->save, i)) {
                    break;
                }
            }
            for (j = 0; j < 20; j++) {
                func_02015004(&data_027e0064->save, j);
            }
            if (i == 20) {
                func_020132d4(&data_027e0064->save, 0x18);
            }
        }
        if ((u32)data_027e006c->f778 <= 1) {
            func_02014f98(&data_027e0064->save, data_027e0064->fbd8);
            for (i = 0; i < data_027e0094->count; i++) {
                if (!func_0201502c(&data_027e0064->save, i)) {
                    break;
                }
            }
            if (i == 24) {
                func_020132d4(&data_027e0064->save, 0x19);
            }
        }
    }
    {
        Cam_0202b428 *p = data_027e006c->f48;
        if (p->f24 == obj) {
            func_020104d0(p);
        }
    }
    obj->facc = 1;
    obj->facd = a1;
}
#pragma thumb reset
