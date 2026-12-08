// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[7]; } Bytes7;
typedef struct { u16 v; Bytes7 s; } Info;
typedef struct { u8 pad0[0x50]; s32 x50; } UnkStruct_0211ecf0;

extern Bytes7 data_020fac34;
extern u8 *data_0210d514;
extern UnkStruct_0211ecf0 data_0211ecf0;
extern u8 data_0211f198[];
extern u8 data_0211f224[];

u8 *func_02079a38(u8 *p, int tag, const void *src, u32 n);
void func_02079974(void *a, int b, void *c, s32 d, int e);

void func_02079be4(void *arg) {
    Info info;
    u8 *p;
    info.v = 0x100;
    info.s = data_020fac34;
    p = func_02079a38(data_0210d514, 1, &info, 2);
    p = func_02079a38(p, 2, &info, 2);
    if (data_0211ecf0.x50 != 0) {
        p = func_02079a38(p, 5, &info, 2);
    }
    p = func_02079a38(p, 3, &info.s, 7);
    if (data_0211ecf0.x50 != 0) {
        p = func_02079a38(p, 4, data_0211f198, 6);
    }
    func_02079974(arg, 2, data_0211f224, p - data_0210d514 + 8, 0);
}

#pragma thumb reset
