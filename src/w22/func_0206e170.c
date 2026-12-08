#include <nitro/types.h>
typedef struct {
    u8 pad0[0x1a88];
    s32 count;
    u32 pad1a8c;
    s32 state;
} UnkWork_0206e170;
typedef struct {
    u32 f0;
    u8 d[0x74];
} UnkOut_0206e170;
extern UnkWork_0206e170 *data_0211bf58;
void func_020d5174(void *dst, s32 c, u32 n);
s32 func_0206e104(s32 idx, UnkOut_0206e170 *out);
#pragma thumb on
s32 func_0206e170(UnkOut_0206e170 *out) {
    s32 i;
    if (data_0211bf58->state != 2) {
        return -1;
    }
    func_020d5174(out, 0, 0x780);
    for (i = 0; i < 16; i++) {
        out[i].f0 = 0;
    }
    for (i = 0; i < data_0211bf58->count; i++) {
        if (func_0206e104(i, &out[i]) == -1) {
            break;
        }
    }
    return 0;
}
#pragma thumb reset
