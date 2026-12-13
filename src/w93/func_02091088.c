#include <nitro/types.h>
#include "w93/ctx454.h"

void func_0206f8fc(void);
BOOL func_02075744(void);
s32 func_0209c83c(void);
void func_020a2fe0(u8 *a, u32 b, u32 c, u32 d);
BOOL func_02091b58(void);
void func_020a303c(u8 *a, u32 k, void (*cb)(void), u32 d);
void func_02091d98(void);
void func_02091dc4(void);
void func_0208fc78(void);
void func_0208fc4c(void);
void func_0208fc98(void);
void func_02091b08(s32 v);
BOOL func_020908ec(void);
void func_020909c0(s32 err, s32 code);
void func_02090910(void);
void func_0208fa00(void);
void func_02092eb8(BOOL v);
void func_0209a590(void);
void func_020b0c00(void *p);

#pragma thumb on
static inline void Tail(void)
{
    if (data_02120454.p->unk39C == 1) {
        if (data_02120454.p->unk360 != 0) {
            func_020b0c00(data_02120454.p->unk360);
            data_02120454.p->unk360 = 0;
        }
        data_02120454.p->unk39C = 0;
    }
}

void func_02091088(void)
{
    func_0206f8fc();
    if (data_02120454.p == 0 || data_02120454.p->state == 0 || func_02075744() != 0) {
        return;
    }
    switch (data_02120454.p->state) {
    case 0:
        break;
    case 1:
        switch (func_0209c83c()) {
        case 1:
            func_020a2fe0(data_02120454.p->unk1C, data_02120454.p->unk98, 0x10, 0xb);
            if (func_02091b58() != 0) {
                return;
            }
            func_020a303c(data_02120454.p->unk1C, 0, func_02091d98, 0);
            if (func_02091b58() != 0) {
                return;
            }
            func_020a303c(data_02120454.p->unk1C, 3, func_02091dc4, 0);
            if (func_02091b58() != 0) {
                return;
            }
            func_020a303c(data_02120454.p->unk1C, 7, func_0208fc78, 0);
            if (func_02091b58() != 0) {
                return;
            }
            func_020a303c(data_02120454.p->unk1C, 1, func_0208fc4c, 0);
            if (func_02091b58() != 0) {
                return;
            }
            func_020a303c(data_02120454.p->unk1C, 2, func_0208fc98, 0);
            if (func_02091b58() != 0) {
                return;
            }
            func_02091b08(2);
            if (func_020908ec() == 0) {
                func_020909c0(2, -0x4e84);
            }
            break;
        case 2:
            func_020909c0(3, -0x4e8e);
            return;
        case 3:
            func_020909c0(4, -0x4e85);
            return;
        }
        break;
    case 2:
        func_02090910();
        break;
    case 3:
        func_0208fa00();
        func_02092eb8(FALSE);
        break;
    case 4:
        func_02092eb8(TRUE);
        func_0208fa00();
        break;
    case 5:
        func_0209a590();
        func_0208fa00();
        if (data_02120454.p->unk364 == 2 || *(volatile u8 *)&data_02120454.p->unk364 == 3) {
            func_02092eb8(TRUE);
        } else if (data_02120454.p->unk0 != 0) {
            func_02092eb8(FALSE);
        }
        break;
    }
    Tail();
}
#pragma thumb reset
