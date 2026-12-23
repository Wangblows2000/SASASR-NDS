#include <nitro/types.h>
#include "libs/DWC/util/util_step_bar.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/os/os_cache.h"

typedef struct UnkStruct_0212036c UnkStruct_0212036c;

struct UnkStruct_0212036c {
    u32 f0;
    u32 *f4;
};

#pragma thumb on

void DWCUtilStepBar_Create(s32 sel) {
    s32 i;
    (*(UnkStruct_0212036c *)sState_util_step_bar).f4 = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0x1c, 4);
    for (i = 0; i < 5; i++) {
        (*(UnkStruct_0212036c *)sState_util_step_bar).f4[i] = (u32)DWCUtilCell_CreateObj(1, kCells_util_step_bar[sel][i], 1);
        DWCUtilObj_SetPriority((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, 0);
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, -42, kPositions_util_step_bar[i].b);
        DWCUtilObj_SetModeAndPalette((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, 0, kPalettes_util_step_bar[sel][i]);
    }
    (*(UnkStruct_0212036c *)sState_util_step_bar).f4[5] = ((u32 (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilStepBar_SlideInStep1Task), 0, 0x78);
    DWCUtilStepBar_LoadPicture(sel);
    DWCUtilSound_PlaySe(0xd);
}

void DWCUtilStepBar_SlideInStep1Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[0], 0, (u8 *)&y, (u8 *)&x);
    y += 8;
    if (y < 0x20 || y > 0x100) {
        for (i = 0; i < 5; i++) {
            DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
        }
        return;
    }
    y = 0x20;
    for (i = 0; i < 5; i++) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    DWCUtilTask_SetFunction(task, (s32)DWCUtilStepBar_SlideInArrow1Task);
}

void DWCUtilStepBar_SlideInArrow1Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[1], 0, (u8 *)&y, (u8 *)&x);
    y += 8;
    if (y < 0x50 || y > 0x100) {
        for (i = 1; i < 5; i++) {
            DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
        }
        return;
    }
    y = 0x50;
    for (i = 1; i < 5; i++) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    DWCUtilTask_SetFunction(task, (s32)DWCUtilStepBar_SlideInStep2Task);
}

void DWCUtilStepBar_SlideInStep2Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[2], 0, (u8 *)&y, (u8 *)&x);
    y += 8;
    if (y < 0x68 || y > 0x100) {
        for (i = 2; i < 5; i++) {
            DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
        }
        return;
    }
    y = 0x68;
    for (i = 2; i < 5; i++) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    DWCUtilTask_SetFunction(task, (s32)DWCUtilStepBar_SlideInArrow2Task);
}

void DWCUtilStepBar_SlideInArrow2Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[3], 0, (u8 *)&y, (u8 *)&x);
    y += 8;
    if (y < 0x98 || y > 0x100) {
        for (i = 3; i < 5; i++) {
            DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
        }
        return;
    }
    y = 0x98;
    for (i = 3; i < 5; i++) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    DWCUtilTask_SetFunction(task, (s32)DWCUtilStepBar_SlideInStep3Task);
}

void DWCUtilStepBar_SlideInStep3Task(void *task) {
    s32 y;
    s32 x;
    UnkStruct_0212036c *d = &(*(UnkStruct_0212036c *)sState_util_step_bar);
    DWCUtilObj_GetPosition((u8 *)d->f4[4], 0, (u8 *)&y, (u8 *)&x);
    y += 8;
    if (y < 0xb0 || y > 0x100) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[4], -1, y, 0x21);
        return;
    }
    y = 0xb0;
    DWCUtilObj_SetPosition((DWCUtilObj *)d->f4[4], -1, y, 0x21);
    DWCUtilTask_SetFunction(task, (s32)((void (*)(void *))DWCUtilStepBar_EndSlideInTask));
}

void DWCUtilStepBar_EndSlideInTask(s32 p0) {
    DWCUtilTask_DeleteLater(0, p0);
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_util_step_bar + 0x4) + 0x14) = 0;
}

void DWCUtilStepBar_Close(void) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)sState_util_step_bar + 0x4) + 0x18) = 1;
    s32 t0 = ((s32 (*)())DWCUtilTask_Add)(0, (u32)DWCUtilStepBar_SlideOutStep3Task, 0, 0x78);
    *(u32 *)((u8 *)*(u32 *)((u8 *)sState_util_step_bar + 0x4) + 0x14) = t0;
}

void DWCUtilStepBar_SetStep(s32 sel) {
    s32 i;
    for (i = 0; i < 5; i += 2) {
        DWCUtilCell_CopyToOam(1, kCells_util_step_bar[sel][i], (u8 *)DWCUtilObj_GetOam((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], 0));
        DWCUtilObj_SetPriority((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, 0);
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, kPositions_util_step_bar[i].a, kPositions_util_step_bar[i].b);
        DWCUtilObj_SetModeAndPalette((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, 0, kPalettes_util_step_bar[sel][i]);
    }
    DWCUtilStepBar_LoadPicture(sel);
}

s32 DWCUtilStepBar_IsMoving(void) {
    if (*(u32 *)((u8 *)*(u32 *)((u8 *)sState_util_step_bar + 0x4) + 0x14) != 0) {
        return 1;
    }
    return 0;
}

void DWCUtilStepBar_SlideOutStep3Task(void *task) {
    s32 y;
    s32 x;
    UnkStruct_0212036c *d = (UnkStruct_0212036c *)&sState_util_step_bar;
    DWCUtilObj_GetPosition((u8 *)d->f4[4], 0, (u8 *)&y, (u8 *)&x);
    y -= 8;
    if (y > 0x98) {
        DWCUtilObj_SetPosition((DWCUtilObj *)d->f4[4], -1, y, 0x21);
        return;
    }
    y = 0x98;
    DWCUtilObj_SetPosition((DWCUtilObj *)d->f4[4], -1, y, 0x21);
    DWCUtilTask_SetFunction(task, (s32)DWCUtilStepBar_SlideOutArrow2Task);
}

void DWCUtilStepBar_SlideOutArrow2Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[3], 0, (u8 *)&y, (u8 *)&x);
    y -= 8;
    if (y > 0x68) {
        for (i = 3; i < 5; i++) {
            DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
        }
        return;
    }
    y = 0x68;
    for (i = 3; i < 5; i++) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    DWCUtilTask_SetFunction(task, (s32)DWCUtilStepBar_SlideOutStep2Task);
}

void DWCUtilStepBar_SlideOutStep2Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[2], 0, (u8 *)&y, (u8 *)&x);
    y -= 8;
    if (y > 0x50) {
        for (i = 2; i < 5; i++) {
            DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
        }
        return;
    }
    y = 0x50;
    for (i = 2; i < 5; i++) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    DWCUtilTask_SetFunction(task, (s32)DWCUtilStepBar_SlideOutArrow1Task);
}

void DWCUtilStepBar_SlideOutArrow1Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[1], 0, (u8 *)&y, (u8 *)&x);
    y -= 8;
    if (y > 0x20) {
        for (i = 1; i < 5; i++) {
            DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
        }
        return;
    }
    y = 0x20;
    for (i = 1; i < 5; i++) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    DWCUtilTask_SetFunction(task, (s32)DWCUtilStepBar_SlideOutStep1Task);
}

void DWCUtilStepBar_SlideOutStep1Task(void *task) {
    s32 y;
    s32 x;
    s32 i;
    DWCUtilObj_GetPosition((u8 *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[0], 0, (u8 *)&y, (u8 *)&x);
    y -= 8;
    for (i = 0; i < 5; i++) {
        DWCUtilObj_SetPosition((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i], -1, y, kPositions_util_step_bar[i].b);
    }
    if (y <= 0x1d6 && y >= 0x100) {
        DWCUtilTask_DeleteLater(0, (s32)task);
        for (i = 0; i < 5; i++) {
            DWCUtilObj_Destroy((DWCUtilObj *)(*(UnkStruct_0212036c *)sState_util_step_bar).f4[i]);
        }
        DWCUtilHeap_FreeAndClear((u8 *)&data_02120370);
    }
}

s32 DWCUtilStepBar_IsClosed(void) {
    s32 t0 = *(u32 *)((u8 *)sState_util_step_bar + 0x4);
    if (t0 == 0) {
        return 1;
    }
    if (*(u8 *)((u8 *)t0 + 0x18) == 0) {
        return 1;
    }
    return 0;
}

void DWCUtilStepBar_LoadPicture(s32 p0) {
    s32 t0 = ((s32 (*)())DWCUtil_LocalizePath)(*(u32 *)((u8 *)kFiles_util_step_bar + ((s32)p0 << 2)), ((s32)p0 << 2));
    s32 t1 = (s32)DWCUtilFile_Load((const char *)t0, 0, 4);
    *(u32 *)sState_util_step_bar = t1;
    DWCUtilTask_Add(1, (u32)DWCUtilStepBar_UploadPictureTask, 0, 0x78);
}

void DWCUtilStepBar_UploadPictureTask(s32 p0) {
    DC_FlushRange((void *)(*(u32 *)sState_util_step_bar), 0x600);
    GXS_LoadBG1Scr(*(u32 *)sState_util_step_bar, 0, 0x600);
    ((s32 (*)())DWCUtilFile_Unload)(*(u32 *)sState_util_step_bar);
    DWCUtilTask_DeleteLater(1, p0);
}

#pragma thumb reset

