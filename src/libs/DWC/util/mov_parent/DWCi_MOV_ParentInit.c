#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x648];
    u16 f648;           /* 0x648 */
    u16 f64a;           /* 0x64a */
    u8 f64c[0xa90 - 0x64c];
    u8 fa90;            /* 0xa90 */
    u8 fa91;            /* 0xa91 */
    u8 fa92;            /* 0xa92 */
    u8 pada93[0xa9c - 0xa93];
    u32 fa9c;           /* 0xa9c */
    u8 padaa0[4];
    u32 faa4;           /* 0xaa4 */
    u8 padaa8[0xab4 - 0xaa8];
    u32 fab4[6];        /* 0xab4 */
    u8 facc;            /* 0xacc */
    u8 padacd[0xb00 - 0xacd];
    u8 fb00[1];         /* 0xb00 */
} UnkWork_02120388;

typedef struct {
    u32 v[6];
    u8 b18;
} UnkParam_0208b8c8;

extern UnkWork_02120388 *sWork_mov_parent;
extern void DWCi_MOV_MBP_SetWork(void *p);
extern void DWCi_MOV_ParentClearBuffers(void);
extern void OS_GetTick(void);
extern void DWCi_BACKUPlRead(void *p);
extern u32 DWCUtilConfig_GetData(void);

void DWCi_MOV_ParentInit(UnkWork_02120388 *work, const UnkParam_0208b8c8 *param) {
    sWork_mov_parent = work;
    DWCi_MOV_MBP_SetWork(work->fb00);
    sWork_mov_parent->f648 = 0;
    sWork_mov_parent->f64a = 0;
    sWork_mov_parent->fa90 = 1;
    sWork_mov_parent->fa91 = 1;
    sWork_mov_parent->fa9c = 0;
    DWCi_MOV_ParentClearBuffers();
    sWork_mov_parent->fab4[0] = param->v[0];
    sWork_mov_parent->fab4[1] = param->v[1];
    sWork_mov_parent->fab4[2] = param->v[2];
    sWork_mov_parent->fab4[3] = param->v[3];
    sWork_mov_parent->fab4[4] = param->v[4];
    sWork_mov_parent->fab4[5] = param->v[5];
    sWork_mov_parent->fa92 = param->b18;
    sWork_mov_parent->facc = 2;
    OS_GetTick();
    DWCi_BACKUPlRead(sWork_mov_parent->f64c);
    OS_GetTick();
    sWork_mov_parent->faa4 = DWCUtilConfig_GetData();
}

#pragma thumb reset
