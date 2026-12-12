#include <nitro/types.h>

typedef struct {
    u8 f0;
    u8 swapped; /* 0x01 */
    u8 pending; /* 0x02 */
} UnkStruct_02114fcc;

extern u8 data_027e0000[];
extern void *data_021151c4;
extern void *data_02118474;
extern UnkStruct_02114fcc data_02114fcc;

void func_0203c34c(void *p);
void func_020d8478(u32 cycles);
void func_02067848(void);
void func_0204a04c(void *p);
void func_020cfe90(void);
void func_020cfea0(void);
void func_020cfd08(s32 v);
void func_020cfcac(s32 v);
void func_020cfc94(s32 v);
void func_020ce3d0(s32 a, s32 b, s32 c);
void func_020ce41c(s32 a);

#define REG_VCOUNT     (*(vu16 *)0x04000006)
#define REG_DISP3DCNT  (*(vu32 *)0x04000600)
#define REG_POWCNT     (*(vu16 *)0x04000304)
#define REG_DISPCAPCNT (*(vu32 *)0x04000064)
#define REG_DB_DISPCNT (*(vu32 *)0x04001000)
#define REG_DB_BG2CNT  (*(vu16 *)0x0400100c)

#pragma thumb on

static inline s32 GetVCount_020390d4(void)
{
    return REG_VCOUNT;
}

void func_020390d4(void)
{
    if (data_021151c4 != NULL) {
        func_0203c34c(data_021151c4);
    }
    while (GetVCount_020390d4() <= 0xc1) {
        func_020d8478(0x188);
    }
    func_02067848();
    if (data_02118474 != NULL) {
        func_0204a04c(data_02118474);
    }
    if (!(REG_DISP3DCNT & 0x08000000) && data_02114fcc.pending) {
        if (data_02114fcc.swapped) {
            REG_POWCNT = (u16)(REG_POWCNT & ~0x8000);
            func_020cfe90();
            func_020cfd08(8);
            func_020cfc94(4);
            REG_DISPCAPCNT = 0x81320010;
            func_020ce3d0(0xa, 0, 1);
            func_020ce41c(5);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1000;
        } else {
            REG_POWCNT = (u16)(REG_POWCNT | 0x8000);
            func_020cfea0();
            func_020cfcac(4);
            func_020cfc94(8);
            REG_DISPCAPCNT = 0x81330010;
            func_020ce3d0(0xe, 0, 1);
            func_020ce41c(5);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x400;
            REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & 0x43) | 0x4084);
            REG_DB_BG2CNT = (u16)(REG_DB_BG2CNT & ~3);
            REG_DB_BG2CNT = (u16)(REG_DB_BG2CNT & 0xffbf);
        }
        data_02114fcc.swapped = !data_02114fcc.swapped;
        data_02114fcc.pending = 0;
    }
    *(vu32 *)((u32)data_027e0000 + 0x3ff8) |= 1;
}

#pragma thumb reset
