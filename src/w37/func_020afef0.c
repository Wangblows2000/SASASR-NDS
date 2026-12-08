#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 w[0x36]; } UnkStruct_020afef0_cfg;
typedef struct { u8 pad0[0xc]; s32 unkc; s32 unk10; } UnkStruct_020afef0_tail;
typedef void (*CbFn_020afef0)(s32, UnkStruct_020afef0_cfg);
typedef struct {
    u8 pad0[8];
    s32 unk8;
    CbFn_020afef0 cb;   /* 0x0c */
    u32 lastTime;       /* 0x10 */
} UnkStruct_020afef0_g;
typedef struct { s32 unk0; s32 sock4; s32 sock8; } UnkStruct_020afef0_s;

extern UnkStruct_020afef0_g data_0212170c;
extern UnkStruct_020afef0_cfg data_02121738;
extern UnkStruct_020afef0_tail data_021217b8;
extern UnkStruct_020afef0_s data_02111848;
u32 func_0209c198(void);
BOOL func_020af708(s32, UnkStruct_020afef0_cfg *);
s32 func_020af710(UnkStruct_020afef0_cfg *);
void func_0209bd10(s32);

BOOL func_020afef0(s32 h) {
    BOOL r = TRUE;
    if (h != -1) {
        if (func_0209c198() - data_0212170c.lastTime < 10000) {
            r = func_020af708(h, &data_02121738);
        } else {
            r = FALSE;
        }
        if (!r) {
            data_0212170c.cb(func_020af710(&data_02121738), data_02121738);
            data_02111848.unk0 = data_021217b8.unkc;
            data_0212170c.unk8 = data_021217b8.unk10;
            if (data_02111848.sock8 != -1) func_0209bd10(data_02111848.sock8);
            data_02111848.sock8 = -1;
            if (data_02111848.sock4 != -1) func_0209bd10(data_02111848.sock4);
            data_02111848.sock4 = -1;
        }
    }
    return r;
}

#pragma thumb reset
