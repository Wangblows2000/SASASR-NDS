// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02032380 {
    u32 v;
};

struct UnkStruct_02032380 {
    s32 f0;
    u8 f4;
};

extern "C" {
extern UnkStruct_02032380 *data_02114ed0;
extern void *data_02106de4[];
extern char data_02106e88[];
extern char data_02106e04[];
extern char data_02106e98[];
extern void *data_021145cc;
u32 func_0203b000(Hash_02032380 *h, const char *s);
BOOL func_0203b084(void);
void func_02038350(void *p);
void func_02005c60(void *a, Hash_02032380 b, Hash_02032380 c);
void func_02005aac(void *a, Hash_02032380 b);
}

#pragma thumb on

static inline Hash_02032380 MakeHashCopy_02032380(Hash_02032380 *t, const char *s)
{
    Hash_02032380 r;
    r.v = t->v = func_0203b000(t, s);
    return r;
}

extern "C" void func_02032380(void)
{
    Hash_02032380 h3;
    Hash_02032380 h2b;
    Hash_02032380 h2a;
    Hash_02032380 h1b;
    Hash_02032380 h1a;

    data_02114ed0->f0 = 0;
    data_02114ed0->f4 = 0;
    if (func_0203b084()) {
        func_02038350(data_02106de4[0]);
        func_02038350(data_02106de4[1]);
    } else {
        Hash_02032380 v1 = MakeHashCopy_02032380(&h1b, data_02106e88);
        h1a.v = func_0203b000(&h1a, data_02106e04);
        func_02005c60(data_021145cc, h1a, v1);
        Hash_02032380 v2 = MakeHashCopy_02032380(&h2b, data_02106e98);
        h2a.v = func_0203b000(&h2a, data_02106e04);
        func_02005c60(data_021145cc, h2a, v2);
    }
    h3.v = func_0203b000(&h3, data_02106e04);
    func_02005aac(data_021145cc, h3);
}

#pragma thumb reset
