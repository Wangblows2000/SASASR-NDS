#include <nitro/types.h>
#include <w62/wm380.h>

#pragma thumb on

extern u8 data_0210e84c[];
extern u8 data_0210e864[];
extern u8 data_0210e8ac[];

void func_020d86f4(void);
u16 func_020de8f0(void);
s32 func_0208ada8(void);

/* The target keeps a dead `movs r0,#0` after the func_020d86f4 call: the 0 of
 * an assert-style `(cond) || (panic(), 0)`. It survives only when that 0 goes
 * through one more ?: and with this pragma. The exact spelling is inferred
 * from the code generation; the original macro is unknown. */
#pragma opt_optimizecontrolflow off

static inline BOOL Panic_0208b658(void) {
    func_020d86f4();
    return FALSE;
}

static inline BOOL Fail_0208b658(void) {
    BOOL r = Panic_0208b658();
    return r ? r : FALSE;
}

s32 func_0208b658(s32 mode, u16 a, u16 b) {
    (void)(data_02120380.f4->f40 == 1 || Fail_0208b658());
    data_02120380.f4->f12a4 = 0x180;
    data_02120380.f4->f12a0 = 0xe0;
    if (data_02120380.log) {
        data_02120380.log(0x08000000, data_0210e84c, data_02120380.f4->f12a4);
    }
    if (data_02120380.log) {
        data_02120380.log(0x08000000, data_0210e864, data_02120380.f4->f12a0);
    }
    data_02120380.f4->f44 = mode;
    func_0208ad44(3);
    data_02120380.f4->fc = a;
    data_02120380.f4->f32 = b;
    data_02120380.f4->f18 = func_020de8f0();
    data_02120380.f4->f34 = 0xd0;
    data_02120380.f4->f36 = 0x44;
    data_02120380.f4->f10 = 2;
    data_02120380.f4->f16 = 0;
    data_02120380.f4->f12 = 0;
    data_02120380.f4->fe = 1;
    data_02120380.f4->f14 = (mode == 2) ? 1 : 0;
    if (mode == 0 || mode == 2 || mode == 4) {
        return func_0208ada8();
    }
    if (data_02120380.log) {
        data_02120380.log(0x08000000, data_0210e8ac, mode);
    }
    return 0;
}

#pragma opt_optimizecontrolflow reset
#pragma thumb reset
