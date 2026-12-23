// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_0200d8b8 { u32 v; };

struct Info_0200d8b8 {
    u8 language;
    u8 pad[0x53];
};

struct Ent_0200d8b8 {
    u32 f0;
    s32 f4;
    s32 f8;
    u8 fc;
};

struct Obj_0200d8b8 {
    void *vt;
    u8 f4;
    s32 f8;
    s16 fc;
    u8 fe;
    u8 ff;
    void *f10;
    Ent_0200d8b8 ents[6];
    Ent_0200d8b8 *ptrs[6];
    u8 pad8c[0x98 - 0x8c];
    s32 f98;
    s32 f9c;
    u8 pada0[0xb0 - 0xa0];
    void *fb0;
};

struct G_0200d8b8 {
    u8 pad[0xb08];
    s32 fb08;
};

extern "C" {

extern void *data_02103b38[];
extern u32 data_027e0074[];
extern void *data_02115168;
extern G_0200d8b8 *data_027e0064;
extern const char *data_02103b10[];
extern char data_02103c70[];

void func_02037fe0(s32 id);
void func_02037ff8(void);
void func_0203b214(void *);
void *func_02038328(u32);
void *func_0200d418(void *);
void func_0200d458(void *);
void func_020d8578(Info_0200d8b8 *);
u32 func_0203b000(Hash_0200d8b8 *, const char *);
void *func_0203ec04(const char *, Hash_0200d8b8, s32);
Obj_0200d8b8 *func_0200d8b8(Obj_0200d8b8 *o);

}

static inline BOOL IsMode2_0200d8b8(void)
{
    return (BOOL)(*(u16 *)0x02fffc40 == 2 ? TRUE : FALSE);
}

#pragma thumb on

Obj_0200d8b8 *func_0200d8b8(Obj_0200d8b8 *o)
{
    Hash_0200d8b8 h;
    Info_0200d8b8 info;
    s32 i;
    s32 mode;
    void *p;
    const char *name;

    o->f4 = 1;
    o->f8 = -1;
    o->fc = -1;
    o->fe = 0;
    o->ff = 1;
    o->vt = data_02103b38;
    o->f98 = 0;
    func_02037fe0(1);
    for (i = 0; i < 6; i++) {
        o->ptrs[i] = &o->ents[i];
        o->ents[i].f0 = data_027e0074[i];
        o->ents[i].fc = 0;
        o->ents[i].f4 = 0;
        o->ents[i].f8 = 0;
    }
    func_02037ff8();
    func_0203b214(data_02115168);
    o->f9c = 0;
    o->f10 = 0;
    mode = data_027e0064->fb08;
    if (mode == 0 || mode == 1 || mode == 12) {
        p = func_02038328(0x114);
        if (p != 0) {
            p = func_0200d418(p);
        }
        o->f10 = p;
        func_0200d458(p);
    } else {
        o->f10 = 0;
    }
    if (IsMode2_0200d8b8()) {
        func_020d8578(&info);
        name = data_02103b10[info.language];
        h.v = func_0203b000(&h, data_02103c70);
        o->fb0 = func_0203ec04(name, h, 2);
    }
    return o;
}

#pragma thumb reset
