#include <nitro/types.h>

typedef struct {
    u8 pad0[0xacc - 0x0];
    s32 facc[4]; /* 0xacc */
    s32 fadc; /* 0xadc */
    s32 fae0; /* 0xae0 */
    u8 padae4[0xb08 - 0xae4];
    s32 fb08; /* 0xb08 */
    s32 fb0c; /* 0xb0c */
    s32 fb10; /* 0xb10 */
    s32 fb14; /* 0xb14 */
    s32 fb18; /* 0xb18 */
    s32 fb1c; /* 0xb1c */
    s32 fb20; /* 0xb20 */
    s32 fb24[8]; /* 0xb24 */
    s32 fb44[8]; /* 0xb44 */
    u8 padb64[0xb84 - 0xb64];
    s32 fb84; /* 0xb84 */
    s32 fb88; /* 0xb88 */
    s32 fb8c; /* 0xb8c */
    s32 fb90; /* 0xb90 */
    s32 fb94; /* 0xb94 */
    s32 fb98[11]; /* 0xb98 */
    u8 padbc4[0xbc8 - 0xbc4];
    u8 fbc8; /* 0xbc8 */
    u8 fbc9; /* 0xbc9 */
    u8 fbca; /* 0xbca */
    u8 fbcb; /* 0xbcb */
    u8 padbcc[0xbcf - 0xbcc];
    u8 fbcf; /* 0xbcf */
    u8 fbd0; /* 0xbd0 */
    u8 padbd1[0xbd3 - 0xbd1];
    u8 fbd3; /* 0xbd3 */
    u8 fbd4; /* 0xbd4 */
    u8 fbd5; /* 0xbd5 */
    u8 fbd6; /* 0xbd6 */
    u8 padbd7[0xbe4 - 0xbd7];
    s32 fbe4; /* 0xbe4 */
    u8 fbe8; /* 0xbe8 */
} UnkStruct_02015f1c;

void MIi_CpuClearFast(u32 v, void *dst, u32 size);

#pragma thumb on

void GameData_ResetRaceSetup(UnkStruct_02015f1c *p) {
    s32 i;
    s32 t;
    MIi_CpuClearFast(0, p->facc, 0x13c);
    p->fb0c = 6;
    p->fb08 = 0;
    p->fb10 = 0;
    p->fb20 = 0;
    p->fbcf = 1;
    p->fbd0 = 0;
    p->fb18 = 1;
    p->fb1c = 1;
    p->fb24[0] = 0;
    p->fb44[0] = 5;
    for (i = 1; i < p->fb0c; i++) {
        p->fb24[i] = 1;
        t = i;
        if (i == 2) t = 0;
        p->fb44[i] = t;
    }
    p->fb84 = 0;
    p->fb88 = 1;
    p->fb8c = 0;
    p->fb90 = -1;
    p->fb94 = 0;
    p->fb98[0] = 0;
    p->fbd6 = 0;
    p->fbe4 = 0;
    for (i = 1; i <= 10; i++) {
        p->fb98[i] = i * 10;
    }
    p->fb14 = 0;
    p->fbc8 = 1;
    p->fbc9 = 1;
    p->fbca = 1;
    p->fbcb = 0;
    p->fbd4 = 0;
    p->fbd5 = 1;
    p->fbd3 = 0;
    p->fadc = 0;
    p->fae0 = 0;
    for (i = 0; i < 4; i++) {
        p->facc[i] = 0;
    }
    p->fbe8 = 0;
}

#pragma thumb reset
