#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    s32 f4;
} UnkRes_0203fd70;

typedef struct {
    u8 pad0[0x10];
    UnkRes_0203fd70 *f10;
    u8 pad14[0x3c];
    u32 f50;
    s32 f54;
    u32 f58;
    u32 f5c;
} UnkStruct_0203fd70;

extern u32 data_02117604;
extern u32 data_02117608;
extern u32 data_0211760c;
extern u32 data_02117610;

void func_0203fe54(u32 *, u32);

void func_0203fd70(UnkStruct_0203fd70 *p) {
    u32 *m = NULL;
    if (p->f10->f4 == 0) {
        if (p->f54 == 1) {
            switch (p->f50 & 3) {
            case 1:
                m = &data_0211760c;
                break;
            case 2:
                m = &data_02117608;
                break;
            case 3:
                m = &data_0211760c;
                break;
            }
        }
        if (p->f54 == 2) {
            switch (p->f50 & 3) {
            case 1:
                m = &data_02117604;
                break;
            case 2:
                m = &data_02117610;
                break;
            case 3:
                m = &data_02117604;
                break;
            }
        }
    }
    if (p->f58 & 1) {
        *(vu16 *)0x05000000 = 0;
    }
    if (p->f5c & 1) {
        *(vu16 *)0x05000000 = 0;
    }
    if (p->f58 != 0) {
        func_0203fe54(m, p->f58);
    }
    if (p->f5c != 0) {
        func_0203fe54(m, p->f5c);
    }
}

#pragma thumb reset
