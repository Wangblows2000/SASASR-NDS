// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// data: 0x02106de4-0x02106de8
#include <nitro/types.h>
extern "C" {

typedef struct { u32 v; } Hash_0203228c;

typedef struct {
    void *ptr;
} Ref_0203228c;

typedef struct {
    s32 f0;
    u8 f4;
    u8 pad5[3];
    Ref_0203228c f8;
    u8 padc[0x24 - 0xc];
    Ref_0203228c f24;
} UnkStruct_0203228c;

extern char data_02106e04[];
extern char data_02106e10[];
extern char data_02106e4c[];
extern char data_02106e88[];
extern char data_02106e98[];
extern void *data_021145cc;
extern void *data_02106de8;
u32 func_0203b000(Hash_0203228c *h, const char *s);
void func_02005810(void *m, Hash_0203228c h, void *v);
BOOL func_0203b084(void);
void func_0203b088(const char *name, void *out, s32 *tmp, s32 a);
void *func_02005b18(void *m, Hash_0203228c a, Hash_0203228c b);
void func_0203aef8(Ref_0203228c *r);
void func_0203af64(Ref_0203228c *r);

}
#pragma thumb on

#pragma explicit_zero_data on
extern "C" void *data_02106de4 = 0;
#pragma explicit_zero_data reset
#define DE4 (&data_02106de4)

static inline void Assign_0203228c(Ref_0203228c *r, void *v)
{
    func_0203aef8(r);
    r->ptr = v;
    func_0203af64(r);
}

static inline Hash_0203228c MakeHashCopy_0203228c(Hash_0203228c *t, const char *s)
{
    Hash_0203228c r;
    r.v = t->v = func_0203b000(t, s);
    return r;
}

extern "C" void func_0203228c(UnkStruct_0203228c *p)
{
    Hash_0203228c h3b;
    Hash_0203228c h3a;
    Hash_0203228c h2b;
    Hash_0203228c h2a;
    Hash_0203228c h1;
    s32 tmp;
    h1.v = func_0203b000(&h1, data_02106e04);
    func_02005810(data_021145cc, h1, DE4[2]);
    tmp = 0;
    DE4[0] = NULL;
    if (func_0203b084()) {
        func_0203b088(data_02106e10, DE4, &tmp, 0);
        func_0203b088(data_02106e4c, &data_02106de8, &tmp, 0);
    } else {
        Hash_0203228c vb = MakeHashCopy_0203228c(&h2b, data_02106e88);
        h2a.v = func_0203b000(&h2a, data_02106e04);
        DE4[0] = func_02005b18(data_021145cc, h2a, vb);
        Hash_0203228c vc = MakeHashCopy_0203228c(&h3b, data_02106e98);
        h3a.v = func_0203b000(&h3a, data_02106e04);
        DE4[1] = func_02005b18(data_021145cc, h3a, vc);
    }
    Assign_0203228c(&p->f8, DE4[0]);
    Assign_0203228c(&p->f24, DE4[1]);
    p->f0 = 0;
    p->f4 = 0;
}

#pragma thumb reset
