// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 key;
    u8 pad8[0x5c];
} UnkStruct_02062b60_Ent;

typedef struct {
    u32 f0;
    UnkStruct_02062b60_Ent *ent;
    u16 count;
} UnkStruct_02062b60;

void func_02061cc4(void *d, const void *s);
void func_02062bf4(void *d, const void *s);

#pragma thumb on
void func_02062b60(UnkStruct_02062b60 *t, void *out, void *out2, u32 key) {
    u32 last;
    UnkStruct_02062b60_Ent *e;
    u32 lo;
    u32 i;
    u32 hi;
    if (t->count == 1) {
        func_02061cc4(out, t->ent);
        func_02062bf4(out2, t->ent);
        return;
    }
    last = t->count - 1;
    hi = last;
    lo = 0;
    if (hi > 10) {
        while (lo <= hi) {
            i = (lo + hi) >> 1;
            e = &t->ent[i];
            if (key > e->key && key > e[1].key) {
                lo = i + 1;
            } else if (key < e->key) {
                hi = i - 1;
            } else {
                break;
            }
        }
    } else {
        for (i = lo; i <= hi; i++) {
            e = &t->ent[i];
            if (i + 1 <= hi && e[1].key >= key) {
                break;
            }
        }
    }
    if (key > e->key && i < last) {
        return;
    }
    func_02061cc4(out, e);
    func_02062bf4(out2, e);
}
#pragma thumb reset
