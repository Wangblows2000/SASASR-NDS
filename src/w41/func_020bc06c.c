#include <nitro/types.h>
#include <w41/ip.h>

#pragma thumb on

extern u8 data_021222fa[];
u8 *func_020bbf54(u8 *buf, s32 type);
u8 *func_020bc050(s32 fill, u32 min, u8 *p, u32 len);
u32 func_020bba84(u8 *d, u32 len);

static inline u32 W41_Rand(void) {
    data_02121dd8.seed = data_02121e58.mul * data_02121dd8.seed + data_02121e58.add;
    return (u32)(data_02121dd8.seed >> 32);
}

u32 func_020bc06c(void) {
    u8 *buf = data_021222fa;
    u8 *p;
    data_02121dd8.xid = W41_Rand();
    p = func_020bbf54(buf, 1);
    if (data_02121dd8.reqip != 0) {
        p[0] = 0x32;
        p[1] = 4;
        p[2] = (u16)(data_02121dd8.reqip >> 16) >> 8;
        p[3] = data_02121dd8.reqip >> 16;
        p[4] = (u16)data_02121dd8.reqip >> 8;
        p[5] = data_02121dd8.reqip;
        p += 6;
    }
    *p++ = 0xff;
    func_020bba84(buf, func_020bc050(0, 0x12c, p, p - buf) - buf);
    return data_02121dd8.xid;
}

#pragma thumb reset
