// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkId_0203f258 { u32 v; };

extern "C" u32 func_0203b000(UnkId_0203f258 *h, const char *s);

struct UnkObj_0203f258 {
    u8 pad0[0x28];
    UnkId_0203f258 f28;
    u32 f2c;
    u32 f30;
};

extern "C" {

extern char data_0210800c[];
extern char data_02108014[];
extern char data_02108038[];
extern void *data_021145cc;

BOOL func_02005c60(void *, UnkId_0203f258, UnkId_0203f258);
void func_02005aac(void *, u32);
void func_0203f58c(u32);
void func_0203e384(u32);
void func_0203d634(UnkObj_0203f258 *);
void func_0203d514(UnkObj_0203f258 *);
void func_02038344(void *);

static inline BOOL Has(u32 idv, const char *name) {
    UnkId_0203f258 h;
    UnkId_0203f258 id;
    id.v = idv;
    h.v = func_0203b000(&h, name);
    return func_02005c60(data_021145cc, id, h);
}

void func_0203f258(UnkObj_0203f258 *o) {
    if (o != NULL) {
        u32 id = o->f28.v;
        func_0203d634(o);
        if (!Has(id, data_0210800c)) {
            func_0203f58c(o->f30);
        }
        if (!Has(id, data_02108014)) {
            func_0203e384(o->f2c);
        }
        Has(id, data_02108038);
        func_02005aac(data_021145cc, id);
        if (o != NULL) {
            func_0203d514(o);
            func_02038344(o);
        }
    }
}

}

#pragma thumb reset
