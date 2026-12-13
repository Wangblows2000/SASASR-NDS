#include <nitro/types.h>

typedef struct {
    u32 _0;
    u32 offTime;   /* 0x04 */
    u32 onTime;    /* 0x08 */
    u32 _c;
    u32 _10;
    u32 arg14;     /* 0x14 */
} UnkStruct_020da90c;

extern UnkStruct_020da90c data_0212b6e0;
s32 func_020da50c(u32 x);
void func_020d8478(u32 cycles);
s32 func_020da4d4(u32 x, u32 a, u32 b);
s32 func_020da614(u32 x);
void func_020da28c(void);

#define VBLANK_COUNT (*(vu32 *)0x02fffc3c)
#define REG_POWCNT (*(vu16 *)0x04000304)

#pragma thumb on
BOOL func_020da90c(u32 mode, u32 sub, BOOL force, BOOL alt) {
    switch (mode) {
    case 1:
        if (!force && VBLANK_COUNT - data_0212b6e0.offTime <= 7) {
            return FALSE;
        }
        if (sub != 0) {
            if (alt) {
                while (func_020da50c(sub)) {
                    func_020d8478(0x51d23);
                }
            } else {
                while (func_020da4d4(sub, 0, 0)) {
                    func_020d8478(0x51d23);
                }
            }
        }
        REG_POWCNT |= 1;
        while (func_020da614(data_0212b6e0.arg14)) {
            func_020d8478(0x51d23);
        }
        break;
    case 0:
        while (func_020da614(0)) {
            func_020d8478(0x51d23);
        }
        if (VBLANK_COUNT - data_0212b6e0.onTime <= 2) {
            func_020da28c();
            func_020da28c();
        }
        REG_POWCNT &= 0xfffe;
        data_0212b6e0.offTime = VBLANK_COUNT;
        if (sub != 0) {
            if (alt) {
                while (func_020da50c(sub)) {
                    func_020d8478(0x51d23);
                }
            } else {
                while (func_020da4d4(sub, 0, 0)) {
                    func_020d8478(0x51d23);
                }
            }
        }
        break;
    }
    return TRUE;
}
#pragma thumb reset
