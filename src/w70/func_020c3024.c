#include <nitro/types.h>

typedef struct {
    s32 s0;
    s32 t0;
    s32 s1;
    s32 t1;
    s32 sx;
    s32 sy;
} UnkUV_020c3024;

typedef struct {
    u8 pad0[4];
    s32 zOffset;
    s32 enable;
} UnkStruct_021260e0;

extern UnkStruct_021260e0 data_021260e0;
extern const u16 data_020fe170[3][4];
extern const u16 data_020fe158[3][4];
extern s32 data_02113a58;

void func_020c2e50(const u32 *oam, s32 a, s32 b, s32 c, UnkUV_020c3024 *out);

#define REG_TRANS (*(volatile u32 *)0x04000470)
#define REG_SCALE (*(volatile u32 *)0x0400046c)
#define REG_BEGIN (*(volatile u32 *)0x04000500)
#define REG_END (*(volatile u32 *)0x04000504)
#define REG_TEX (*(volatile u32 *)0x04000488)
#define REG_VTX10 (*(volatile u32 *)0x04000490)

static inline void Trans_020c3024(s32 x, s32 y, s32 z)
{
    REG_TRANS = x;
    REG_TRANS = y;
    REG_TRANS = z;
}

static inline void Scale_020c3024(s32 x, s32 y, s32 z)
{
    REG_SCALE = x;
    REG_SCALE = y;
    REG_SCALE = z;
}

static inline void TexCoord_020c3024(s32 s, s32 t)
{
    REG_TEX = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16);
}

static inline u32 GetRS_020c3024(u32 attr)
{
    u32 rs = attr & 0x300;
    if (rs != 0x100 && rs != 0x300) {
        rs |= attr & 0x30000000;
    }
    return rs;
}

#pragma thumb on
void func_020c3024(s32 x, s32 y, s32 z, const u32 *oam, s32 a, s32 b, s32 c)
{
    UnkUV_020c3024 uv;
    u32 rs;
    s32 zz;

    func_020c2e50(oam, a, b, c, &uv);

    rs = GetRS_020c3024(*oam);

    if (rs == 0x300) {
        s32 shape = *oam & 0xc000c000;
        s32 w = data_020fe170[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] >> 1;
        s32 h = data_020fe158[(shape & 0xc000) >> 14][(shape & 0xc0000000) >> 30] >> 1;
        if (data_021260e0.enable) {
            zz = (z << 12) + data_021260e0.zOffset;
        } else {
            zz = z << 12;
        }
        Trans_020c3024((x + w) << 12, (y + h) << 12, zz);
    } else {
        if (data_021260e0.enable) {
            zz = (z << 12) + data_021260e0.zOffset;
        } else {
            zz = z << 12;
        }
        Trans_020c3024(x << 12, y << 12, zz);
    }

    Scale_020c3024(uv.sx << 12, uv.sy << 12, 0x1000);

    REG_BEGIN = 1;
    TexCoord_020c3024(uv.s0, uv.t1);
    REG_VTX10 = 0x10000;
    TexCoord_020c3024(uv.s1, uv.t1);
    REG_VTX10 = 0x10040;
    TexCoord_020c3024(uv.s1, uv.t0);
    REG_VTX10 = 0x40;
    TexCoord_020c3024(uv.s0, uv.t0);
    REG_VTX10 = 0;
    REG_END = 0;

    if (data_021260e0.enable) {
        data_021260e0.zOffset += data_02113a58;
    }
}
#pragma thumb reset
