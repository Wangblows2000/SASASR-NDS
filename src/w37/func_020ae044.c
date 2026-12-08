#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x34]; s32 unk34; } UnkStruct_020ae044;

extern u8 data_02111718[];
s32 func_020e1324(const void *, const void *, s32);
s32 func_0209c198(void);
BOOL func_020acf70(UnkStruct_020ae044 *, s32, s32);

BOOL func_020ae044(UnkStruct_020ae044 *o, const u8 *data, s32 len) {
    u32 ts;
    u8 *d;
    s32 now;
    if (o->unk34 == 0) return TRUE;
    if (len != 8) return TRUE;
    if (func_020e1324(data, data_02111718, 4) != 0) return TRUE;
    d = (u8 *)&ts;
    d[0] = data[4];
    d[1] = data[5];
    d[2] = data[6];
    d[3] = data[7];
    now = func_0209c198();
    return func_020acf70(o, now - ts, now) ? TRUE : FALSE;
}

#pragma thumb reset
