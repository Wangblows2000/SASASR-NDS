#include <nitro/types.h>
typedef struct {
    u32 pad0;
    u32 key;
    s32 val;
} UnkEnt_0206c3e4;
typedef struct {
    u8 pad0[0x14];
    u32 f14;
} UnkObj_0206c3e4;
#pragma thumb on
s32 ScriptProgram_FindFunction(u32 key, UnkObj_0206c3e4 *o, void *unused) {
    u8 *t;
    s32 lo;
    s32 hi;
    s32 mid;
    UnkEnt_0206c3e4 *e;
    if (o == NULL) {
        return -1;
    }
    t = (u8 *)o + o->f14;
    lo = 0;
    hi = *(u32 *)t;
    for (;;) {
        mid = lo + (hi - lo) / 2;
        e = (UnkEnt_0206c3e4 *)(t + mid * 8);
        if (key == e->key) {
            return e->val;
        }
        if (mid == lo) {
            break;
        }
        if (e->key > key) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    return -1;
}
#pragma thumb reset
