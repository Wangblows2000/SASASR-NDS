#include <nitro/types.h>
#include <w62/wm380.h>

#pragma thumb on

extern u8 data_0210e84c[];
extern u8 data_0210e864[];
extern u8 data_0210e8ac[];

void OS_Terminate(void);
u16 WM_GetDispersionBeaconPeriod(void);
s32 DWCi_MOV_WH_StateInSetParentParam(void);

/* The target keeps a dead `movs r0,#0` after the OS_Terminate call: the 0 of
 * an assert-style `(cond) || (panic(), 0)`. It survives only when that 0 goes
 * through one more ?: and with this pragma. The exact spelling is inferred
 * from the code generation; the original macro is unknown. */
#pragma opt_optimizecontrolflow off

static inline BOOL Panic_0208b658(void) {
    OS_Terminate();
    return FALSE;
}

static inline BOOL Fail_0208b658(void) {
    BOOL r = Panic_0208b658();
    return r ? r : FALSE;
}

s32 DWCi_MOV_WH_ParentConnect(s32 mode, u16 a, u16 b) {
    (void)(sState_mov_wh.f4->f40 == 1 || Fail_0208b658());
    sState_mov_wh.f4->f12a4 = 0x180;
    sState_mov_wh.f4->f12a0 = 0xe0;
    if (sState_mov_wh.log) {
        sState_mov_wh.log(0x08000000, data_0210e84c, sState_mov_wh.f4->f12a4);
    }
    if (sState_mov_wh.log) {
        sState_mov_wh.log(0x08000000, data_0210e864, sState_mov_wh.f4->f12a0);
    }
    sState_mov_wh.f4->f44 = mode;
    DWCi_MOV_WH_ChangeSysState(3);
    sState_mov_wh.f4->fc = a;
    sState_mov_wh.f4->f32 = b;
    sState_mov_wh.f4->f18 = WM_GetDispersionBeaconPeriod();
    sState_mov_wh.f4->f34 = 0xd0;
    sState_mov_wh.f4->f36 = 0x44;
    sState_mov_wh.f4->f10 = 2;
    sState_mov_wh.f4->f16 = 0;
    sState_mov_wh.f4->f12 = 0;
    sState_mov_wh.f4->fe = 1;
    sState_mov_wh.f4->f14 = (mode == 2) ? 1 : 0;
    if (mode == 0 || mode == 2 || mode == 4) {
        return DWCi_MOV_WH_StateInSetParentParam();
    }
    if (sState_mov_wh.log) {
        sState_mov_wh.log(0x08000000, data_0210e8ac, mode);
    }
    return 0;
}

#pragma opt_optimizecontrolflow reset
#pragma thumb reset
