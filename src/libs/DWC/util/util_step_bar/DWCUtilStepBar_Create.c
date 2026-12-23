#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 *f4;
} UnkStruct_0212036c;

typedef struct {
    u16 a;
    u16 b;
} UnkPair_w29;

extern UnkStruct_0212036c sState_util_step_bar;
extern u8 kCells_util_step_bar[][5];
extern u8 kPalettes_util_step_bar[][5];
extern UnkPair_w29 kPositions_util_step_bar[];
void *DWCUtilHeap_Alloc(u32 size, u32 align);
u32 DWCUtilCell_CreateObj(s32 a, s32 b, s32 c);
void DWCUtilObj_SetPriority(u32 h, s32 a, s32 b);
void DWCUtilObj_SetPosition(u32 h, s32 a, s32 b, s32 c);
void DWCUtilObj_SetModeAndPalette(u32 h, s32 a, s32 b, s32 c);
u32 DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtilStepBar_SlideInStep1Task(void);
void DWCUtilStepBar_LoadPicture(s32 sel);
void DWCUtilSound_PlaySe(s32 a);

void DWCUtilStepBar_Create(s32 sel) {
    s32 i;
    sState_util_step_bar.f4 = DWCUtilHeap_Alloc(0x1c, 4);
    for (i = 0; i < 5; i++) {
        sState_util_step_bar.f4[i] = DWCUtilCell_CreateObj(1, kCells_util_step_bar[sel][i], 1);
        DWCUtilObj_SetPriority(sState_util_step_bar.f4[i], -1, 0);
        DWCUtilObj_SetPosition(sState_util_step_bar.f4[i], -1, -42, kPositions_util_step_bar[i].b);
        DWCUtilObj_SetModeAndPalette(sState_util_step_bar.f4[i], -1, 0, kPalettes_util_step_bar[sel][i]);
    }
    sState_util_step_bar.f4[5] = DWCUtilTask_Add(0, DWCUtilStepBar_SlideInStep1Task, 0, 0x78);
    DWCUtilStepBar_LoadPicture(sel);
    DWCUtilSound_PlaySe(0xd);
}

#pragma thumb reset
