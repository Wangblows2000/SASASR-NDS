// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Hash_02016ba8 {
    u32 v;
};

struct VObj_02016ba8 {
    virtual void v0();
    virtual void Delete();
};

extern "C" {

extern VObj_02016ba8 *data_027e006c;
extern void *data_027e0068;
extern char data_0210419c[];
extern char data_02104170[];
extern void *data_021145cc;
extern void *data_02114600;
extern void *data_02115114;
extern void *data_02114ed0;
extern VObj_02016ba8 *data_02114604;

void func_0201f300(void *p);
void func_02038344(void *p);
void func_0200c85c(void *p);
void func_020393fc(void *p);
void func_02032380(void *p);
u32 func_0203b000(Hash_02016ba8 *h, const char *s);
void func_02005aac(void *mgr, Hash_02016ba8 h);
void func_02016ba8(void);

}

#pragma thumb on

void func_02016ba8(void)
{
    Hash_02016ba8 h1;
    Hash_02016ba8 h2;
    void *p;

    if (data_027e006c != 0) {
        data_027e006c->Delete();
    }
    data_027e006c = 0;
    p = data_027e0068;
    if (p != 0) {
        func_0201f300(p);
        func_02038344(p);
    }
    data_027e0068 = 0;
    h1.v = func_0203b000(&h1, data_0210419c);
    func_02005aac(data_021145cc, h1);
    p = data_02114600;
    if (p != 0) {
        func_0200c85c(p);
        func_02038344(p);
    }
    data_02114600 = 0;
    h2.v = func_0203b000(&h2, data_02104170);
    func_02005aac(data_021145cc, h2);
    p = data_02115114;
    if (p != 0) {
        func_020393fc(p);
        func_02038344(p);
    }
    data_02115114 = 0;
    func_02032380(data_02114ed0);
    func_02038344(data_02114ed0);
    data_02114ed0 = 0;
    if (data_02114604 != 0) {
        if (data_02114604 != 0) {
            data_02114604->Delete();
        }
        data_02114604 = 0;
    }
}

#pragma thumb reset
