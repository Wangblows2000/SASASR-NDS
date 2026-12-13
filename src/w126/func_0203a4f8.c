// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Hash_0203a4f8 { u32 v; };

struct UnkStruct_0203a4f8 {
    const void *vtbl;   /* 0x00 */
    u32 key;            /* 0x04 */
    s32 f8;             /* 0x08 */
    s32 fc;             /* 0x0c */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    s32 f18;            /* 0x18 */
    s32 f1c;            /* 0x1c */
    u32 f20;            /* 0x20 */
    Hash_0203a4f8 f24;  /* 0x24 */
    Hash_0203a4f8 f28;  /* 0x28 */
    Hash_0203a4f8 f2c;  /* 0x2c */
    u8 f30;             /* 0x30 */
};

extern "C" {

extern void *data_021145c4;
extern void *data_021145cc;
extern u8 data_02107c18[];
extern char data_02107c20[];
extern char data_02107c28[];
extern char data_02107c34[];

u32 func_0203b000(Hash_0203a4f8 *h, const char *s);
UnkStruct_0203a4f8 *func_02005138(void *mgr, Hash_0203a4f8 key);
void *func_02038328(u32 size);
char *func_020dac5c(char *d, const char *s);
char *func_020dad80(char *d, const char *s);
void func_02005b18(void *mgr, Hash_0203a4f8 a, Hash_0203a4f8 b);
void func_020050b4(void *mgr, UnkStruct_0203a4f8 *p);

static inline Hash_0203a4f8 MakeHash(Hash_0203a4f8 *t, const char *s)
{
    t->v = func_0203b000(t, s);
    return *t;
}

UnkStruct_0203a4f8 *func_0203a4f8(Hash_0203a4f8 hash, const char *name, s32 a2, s32 a3, s32 a4, u8 a5, Hash_0203a4f8 key)
{
    Hash_0203a4f8 h;
    char buf[0x100];
    UnkStruct_0203a4f8 *p;

    h = MakeHash(&h, name);
    if (key.v == (u32)-1) {
        key.v = hash.v + h.v;
    }
    p = func_02005138(data_021145c4, key);
    if (p != NULL) {
        return p;
    }
    p = (UnkStruct_0203a4f8 *)func_02038328(sizeof(UnkStruct_0203a4f8) + 8);
    if (p != NULL) {
        p->key = key.v;
        p->f8 = 0;
        p->vtbl = data_02107c18;
        p->fc = 0;
        p->f10 = -1;
        p->f14 = -1;
        p->f18 = -1;
        p->f1c = -1;
        p->f20 = -1;
        p->f24.v = -1;
        p->f28.v = -1;
        p->f2c.v = -1;
    }
    p->f20 = hash.v;
    func_020dac5c(buf, name);
    func_020dad80(buf, data_02107c20);
    p->f24.v = func_0203b000(&p->f24, buf);
    func_020dac5c(buf, name);
    func_020dad80(buf, data_02107c28);
    p->f2c.v = func_0203b000(&p->f2c, buf);
    func_020dac5c(buf, name);
    func_020dad80(buf, data_02107c34);
    p->f28.v = func_0203b000(&p->f28, buf);
    p->f30 = a5;
    p->f18 = -1;
    p->f1c = -1;
    p->fc = a2;
    p->f10 = a3;
    p->f14 = a4;
    if (a5) {
        func_02005b18(data_021145cc, hash, p->f24);
        if (p->fc != 7) {
            func_02005b18(data_021145cc, hash, p->f2c);
        }
        if (p->fc == 5) {
            func_02005b18(data_021145cc, hash, p->f28);
        }
    }
    func_020050b4(data_021145c4, p);
    return p;
}

}

#pragma thumb reset
