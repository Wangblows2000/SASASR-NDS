#include <nitro/types.h>
typedef struct {
    u8 d[0x70];
} UnkEnt_0206e104;
typedef struct {
    u8 pad0[0x1348];
    UnkEnt_0206e104 ent[16];
    u16 link[16];
    u8 pad1a68[0x20];
    s32 count;
    u32 pad1a8c;
    s32 state;
} UnkWork_0206e104;
typedef struct {
    u32 f0;
    u16 link;
    u8 d[0x70];
} UnkOut_0206e104;
extern UnkWork_0206e104 *data_0211bf58;
void func_020d5174(void *dst, s32 c, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
#pragma thumb on
s32 func_0206e104(s32 idx, UnkOut_0206e104 *out) {
    if (data_0211bf58->state != 2) {
        return -1;
    }
    if (idx < 0 || idx >= data_0211bf58->count) {
        return -1;
    }
    func_020d5174(out, 0, 0x78);
    out->f0 = 1;
    out->link = data_0211bf58->link[idx];
    func_020d5208(&data_0211bf58->ent[idx], out->d, 0x70);
    return 0;
}
#pragma thumb reset
