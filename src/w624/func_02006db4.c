// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

typedef struct { u32 v; } Hash_02006db4;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1c;
    u8 pad20[8];
} Ent_02006db4;

typedef struct {
    s32 cur;
    u8 pad4[8];
    Ent_02006db4 *tab;
} G94_02006db4;

typedef struct {
    void *vt;
    void *owner;
} L_02006db4;

typedef struct {
    void *owner;      /* 0x00 */
    u8 pad4[0x30];
    s32 f34;
    s32 f38;
    s32 f3c;
    u8 f40;
    u8 f41;
    u8 pad42[2];
    s32 f44;
    L_02006db4 l48;
    u8 f50[4];
} Sub4c_02006db4;

typedef struct {
    void *vtbl;       /* 0x00 */
    bool f4;
    u8 pad5[3];
    s32 f8;
    s16 fc;
    bool fe;
    bool ff;
    bool f10;
    u8 pad11[7];
    void *f18;
    void *f1c;
    void *f20;
    L_02006db4 l24;
    u8 f2c[0xc];
    bool f38;
    bool f39;
    s16 f3a;
    s16 f3c;
    u8 pad3e[2];
    s32 f40;
    s32 f44;
    void *f48;
    Sub4c_02006db4 s4c;
    u8 padA0[0x11c - 0xa0];
    s16 f11c;
} Obj_02006db4;

extern "C" {
void *__memcpy(void *, const void *, unsigned long);
extern u8 data_021031ec[];
extern u8 data_021031d8[];
extern void *data_02115168;
extern u8 data_02118c80[];
extern char data_02103274[];
extern u8 data_02118c0c[];
extern char data_02103288[];
extern char data_02103290[];
extern G94_02006db4 *data_027e0094;
extern const char data_0210329c[];
extern const char data_021032a4[];
extern const char data_021032ac[];
extern const char data_021032b4[];
extern const char data_021032b8[];
extern const char data_021032c0[];
extern const char data_021032c4[];
extern const char data_021032cc[];
extern const char data_021032d4[];
extern const char data_021032dc[];
extern const char data_021032c8[];
extern char data_021032e4[];
extern char data_021032f8[];
extern u32 data_021145f8;
extern u32 data_021145fc;
extern u32 data_021145f4;

void *func_02038338(u32 size);
void func_02037fe0(s32 id);
const char *func_0203b3e8(void *p);
void *func_02065490(void *mgr, const char *dir, const char *name);
void func_020655c8(void *mgr, void *res);
BOOL func_02064a0c(void *p, u32 key, s32 a, s32 b);
void func_02064ba8(void *p, u32 key, s32 a);
void func_02064bf8(void *p, u32 key, void *a);
void func_02037ff8(void);
void func_0203b214(void *p);
u32 func_0203b000(Hash_02006db4 *h, const char *s);
s32 func_020d680c(char *dst, const char *fmt, ...);
void *func_0203ef94(const char *s, Hash_02006db4 h, s32 n);
Obj_02006db4 *func_02006db4(Obj_02006db4 *self);
}

#pragma thumb on
/* Without this the f1c argument is folded into the printf call and the
 * 1 constants are shared with the constructor part. */
#pragma opt_propagation off

static inline Ent_02006db4 *Cur_02006db4(G94_02006db4 *g)
{
    return &g->tab[g->cur];
}

Obj_02006db4 *func_02006db4(Obj_02006db4 *self)
{
    Hash_02006db4 h1;
    Hash_02006db4 h2;
    L_02006db4 *l;
    Sub4c_02006db4 *sub;
    void **gp;
    s32 n;

    self->f4 = true;
    self->f8 = -1;
    self->fc = -1;
    self->fe = false;
    self->ff = true;
    self->f10 = false;
    self->f18 = 0;
    self->vtbl = data_021031ec;
    l = &self->l24;
    l->vt = data_021031d8;
    l->owner = self->f2c;
    self->f40 = 0;
    self->f44 = 0x10;
    self->f48 = func_02038338(self->f44 * 4);
    sub = &self->s4c;
    sub->f40 = 0;
    sub->f41 = 0;
    sub->f34 = 0;
    sub->f38 = 0;
    sub->f3c = 0;
    sub->f44 = 0;
    l = &sub->l48;
    l->vt = data_021031d8;
    l->owner = sub->f50;
    self->f38 = true;
    self->f39 = true;
    self->s4c.owner = self;
    self->f3a = 0;
    self->f3c = 0;
    /* second (dead) reset: emits no code, but it is needed for the match since the
     * compiler splits long basic blocks by statement count */
    self->f3a = 0;
    self->f3c = 0;

    func_02037fe0(1);
    gp = &data_02115168;
    self->f18 = func_02065490(data_02118c80, data_02103274, func_0203b3e8(*gp));
    func_020655c8(data_02118c80, self->f18);
    func_02064a0c(data_02118c0c, 0x81b5abbd, 1, 1);
    func_02064ba8(data_02118c0c, 0x6d1ea16e, 1);
    func_02064ba8(data_02118c0c, 0x810ae9dc, 1);
    func_02064ba8(data_02118c0c, 0x28e9fb04, 1);
    func_02064ba8(data_02118c0c, 0x8755e7cb, 1);
    func_02064bf8(data_02118c0c, 0x67eeada2, &self->l24);
    func_02037ff8();
    func_0203b214(*gp);

    h1.v = func_0203b000(&h1, data_02103288);
    h2.v = func_0203b000(&h2, data_02103290);
    char name[8] = {0};
    char path[0x40] = {0};

    switch (Cur_02006db4(data_027e0094)->f18) {
    case 1:
        __memcpy(name, data_0210329c, 7);
        break;
    case 6:
        __memcpy(name, data_021032a4, 5);
        break;
    case 5:
        __memcpy(name, data_021032ac, 7);
        break;
    case 4:
        __memcpy(name, data_021032b4, 3);
        break;
    case 3:
        __memcpy(name, data_021032b8, 5);
        break;
    case 7:
        __memcpy(name, data_021032c0, 4);
        break;
    case 2:
        __memcpy(name, data_021032c4, 4);
        break;
    case 0:
        __memcpy(name, data_021032c8, 4);
        break;
    case 8:
        __memcpy(name, data_021032cc, 5);
        break;
    case 9:
        __memcpy(name, data_021032d4, 5);
        break;
    case 10:
        __memcpy(name, data_021032dc, 6);
        break;
    default:
        __memcpy(name, data_021032c8, 4);
        break;
    }

    n = Cur_02006db4(data_027e0094)->f1c;
    func_020d680c(path, data_021032e4, name, n);
    self->f1c = func_0203ef94(path, h1, 2);
    n = Cur_02006db4(data_027e0094)->f1c;
    func_020d680c(path, data_021032f8, name, n);
    self->f20 = func_0203ef94(path, h2, 2);
    data_021145f8 = 0;
    data_021145fc = 0;
    data_021145f4 = 0;
    self->f11c = -1;
    return self;
}

#pragma thumb reset
