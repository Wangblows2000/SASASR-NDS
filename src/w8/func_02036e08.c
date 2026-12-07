#include <nitro/types.h>

typedef struct { u32 a, b; } UnkTmp_02036e08;

typedef struct {
    u32 data[14];
    u8 f38;
    u8 f39;
    u8 f3a;
    u8 pad3b;
    s32 f3c;
    s32 f40;
    u8 f44;
    u8 pad45[3];
    s32 f48;
    u8 pad4c;
    u8 f4d;
    u8 pad4e[2];
    u8 f50;
} UnkStruct_02036e08;

void func_020d9ca0(void);
BOOL func_020d9ce4(UnkTmp_02036e08 *);
void func_020d9d60(UnkTmp_02036e08 *);

#pragma thumb on
static inline BOOL open_02036e08(UnkStruct_02036e08 *o)
{
    UnkTmp_02036e08 t;
    if (o->f38 != 0) {
        return TRUE;
    }
    if (o->f3a == 0) {
        return FALSE;
    }
    if (o->f39 != 0) {
        o->f38 = TRUE;
        return TRUE;
    }
    func_020d9ca0();
    if (!func_020d9ce4(&t)) {
        o->f3a = FALSE;
        return FALSE;
    }
    func_020d9d60(&t);
    o->f38 = TRUE;
    return TRUE;
}

UnkStruct_02036e08 *func_02036e08(UnkStruct_02036e08 *o, BOOL open)
{
    u32 *p = o->data;
    do {
        *p++ = 0;
    } while (p < (u32 *)&o->f38);
    o->f38 = 0;
    o->f39 = 0;
    o->f3a = 1;
    o->f3c = -1;
    o->f40 = -1;
    o->f44 = 0;
    o->f48 = 0;
    o->f50 = 0;
    if (open) {
        open_02036e08(o);
    }
    o->f4d = 0;
    return o;
}
#pragma thumb reset
