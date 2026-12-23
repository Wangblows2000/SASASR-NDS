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

extern UnkStruct_020afef0_g sStatics_natneg;
extern UnkStruct_020afef0_cfg sNat_natneg;
extern UnkStruct_020afef0_tail data_021217b8;
extern UnkStruct_020afef0_s sData_natneg;
u32 current_time(void);
BOOL NatifyThink(s32, UnkStruct_020afef0_cfg *);
s32 DetermineNatType(UnkStruct_020afef0_cfg *);
void closesocket(s32);

BOOL NatDetectionThink(s32 h) {
    BOOL r = TRUE;
    if (h != -1) {
        if (current_time() - sStatics_natneg.lastTime < 10000) {
            r = NatifyThink(h, &sNat_natneg);
        } else {
            r = FALSE;
        }
        if (!r) {
            sStatics_natneg.cb(DetermineNatType(&sNat_natneg), sNat_natneg);
            sData_natneg.unk0 = data_021217b8.unkc;
            sStatics_natneg.unk8 = data_021217b8.unk10;
            if (sData_natneg.sock8 != -1) closesocket(sData_natneg.sock8);
            sData_natneg.sock8 = -1;
            if (sData_natneg.sock4 != -1) closesocket(sData_natneg.sock4);
            sData_natneg.sock4 = -1;
        }
    }
    return r;
}

#pragma thumb reset
