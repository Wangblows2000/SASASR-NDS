#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    u8 f10;     /* 0x10 */
    u8 pad11;
    u8 f12;     /* 0x12 */
    u8 f13;     /* 0x13 */
    u16 f14;    /* 0x14 */
    u8 pad16[0x1c - 0x16];
    fx32 f1c;   /* 0x1c */
} UnkStruct_0203c34c;

void func_020ce430(vu16 *reg, s32 brightness);
void func_020ce52c(vu16 *reg, s32 plane1, s32 plane2, s32 ev1, s32 ev2, s32 evy);
void func_020ce510(vu16 *reg, s32 plane, s32 evy);

#define REG_MASTER_BRIGHT ((vu16 *)0x0400006c)
#define REG_BLDCNT        ((vu16 *)0x04000050)
#define REG_DB_BLDCNT     ((vu16 *)0x04001050)

#pragma thumb on

void func_0203c34c(UnkStruct_0203c34c *p)
{
    s32 a;
    s32 b;

    if (p->f13) {
        a = p->f1c >> 12;
        b = (p->f1c + 1) >> 13;
        if (p->f14 == 0) {
            b = -b;
        }
        func_020ce430(REG_MASTER_BRIGHT, 0);
        func_020ce52c(REG_BLDCNT, 0x27, 1, 0x1f - a, a, b);
        func_020ce510(REG_DB_BLDCNT, 0x27, b);
        return;
    }
    if (p->f12 && p->f1c != 0 && !p->f10) {
        if (p->f14 == 0) {
            func_020ce430(REG_MASTER_BRIGHT, -((p->f1c >> 12) / 2 + 1));
            func_020ce510(REG_DB_BLDCNT, 0x3f, -((p->f1c >> 12) / 2 + 1));
        } else {
            func_020ce430(REG_MASTER_BRIGHT, (p->f1c >> 12) / 2 + 1);
            func_020ce510(REG_DB_BLDCNT, 0x3f, (p->f1c >> 12) / 2 + 1);
        }
    } else {
        func_020ce430(REG_MASTER_BRIGHT, 0);
        func_020ce510(REG_DB_BLDCNT, 0x3f, 0);
    }
    func_020ce52c(REG_BLDCNT, 0, 0, 0x1f, 0, 0);
}

#pragma thumb reset
