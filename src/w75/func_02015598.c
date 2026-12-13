// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Sub_02015598 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void Refresh();
};

struct G_02015598 {
    u8 pad0[8];
    Sub_02015598 *f8;
    u8 padc[0x1410 - 0xc];
    u8 f1410;
    u8 f1411;
    u8 f1412;
};

typedef struct {
    u32 w[3];
} Key_02015598;

typedef struct {
    u64 id;
    u8 pad8[0x13 - 8];
    u8 mode;
} Entry_02015598;

typedef struct {
    u8 pad0[0x40];
    Key_02015598 keys[64];
    u8 pad340[0x358 - 0x340];
    u64 cur;
    Entry_02015598 ents[64];
} UnkStruct_02015598;

extern "C" {
extern G_02015598 *data_027e0064;
void func_020753c8(UnkStruct_02015598 *o, Key_02015598 *out);
BOOL func_02075430(const Key_02015598 *a, const Key_02015598 *b);
void func_020753a4(Key_02015598 *k, u64 v);
u64 func_02075330(const Key_02015598 *k);
BOOL func_020751c8(const Key_02015598 *k);
void func_02015484(UnkStruct_02015598 *o, u32 i, s32 a, s32 b);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020d5174(void *dst, u8 val, u32 n);
s32 func_02015598(UnkStruct_02015598 *o, const Key_02015598 *key, s32 mode, s32 arg);
}

#pragma thumb on

static inline void Dirty_02015598(void)
{
    if (!data_027e0064->f1410) {
        data_027e0064->f8->Refresh();
    }
    if (!data_027e0064->f1410) {
        data_027e0064->f1412 = 1;
    }
}

s32 func_02015598(UnkStruct_02015598 *o, const Key_02015598 *key, s32 mode, s32 arg)
{
    Key_02015598 tmp;
    u64 id;
    u32 best;
    u32 i;

    func_020753c8(o, &tmp);
    if (func_02075430(&tmp, key)) {
        return 1;
    }
    func_020753a4(&tmp, o->cur);
    if (func_02075430(&tmp, key)) {
        return 1;
    }
    id = func_02075330(key);
    best = 64;
    for (i = 0; i < 64; i++) {
        if (func_020751c8(&o->keys[i])) {
            if ((id != 0 && o->ents[i].id == id) || func_02075430(&o->keys[i], key)) {
                if (mode == 1 && o->ents[i].mode != 1) {
                    o->ents[i].mode = 1;
                    Dirty_02015598();
                }
                func_02015484(o, i, arg, 0);
                if (o->ents[i].id == 0) {
                    o->ents[i].id = func_02075330(key);
                    if (o->ents[i].id != 0) {
                        Dirty_02015598();
                    }
                }
                return 0;
            }
        } else if (i < best) {
            best = i;
        }
    }
    if (best < 64) {
    func_020d5208(key, &o->keys[best], sizeof(Key_02015598));
    func_020d5174(&o->ents[best], 0, sizeof(Entry_02015598));
    o->ents[best].mode = mode;
    func_02015484(o, best, arg, 1);
    o->ents[best].id = func_02075330(key);
    Dirty_02015598();
    return 5;
    }
    return 2;
}

#pragma thumb reset
