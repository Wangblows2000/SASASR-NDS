#include <nitro/types.h>
#include "libs/DWC/util/util_text.h"
#include "game/Main/MainLoop.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/NitroSystem/g2d/g2d_Font.h"

typedef struct UnkStruct_021203a0_DWCUtilText_Init UnkStruct_021203a0_DWCUtilText_Init;

struct UnkStruct_021203a0_DWCUtilText_Init {
    u8 obj[2][8];       /* 0x000 */
    u8 pool[0x660];     /* 0x010 */
    void *queue;        /* 0x670 */
    void *files[2];     /* 0x674 */
    u8 pad67c[4];
};

#pragma thumb on

void DWCUtilText_Init(void) {
    s32 i;
    (*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text) = ((void * (*)(u32, s32))DWCUtilHeap_Alloc)(sizeof(UnkStruct_021203a0_DWCUtilText_Init), 4);
    (*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text)->queue = DWCUtilStack_CreateFilled(0x20, (u32)(*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text)->pool, 0x30);
    if (DWCUtil_GetLanguage() == 6) {
        for (i = 0; i < 2; i++) {
            (*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text)->files[i] = DWCUtilFile_Load(sFontPathsKorean_util_text[i], NULL, 4);
            NNS_G2dFontInitUTF16((*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text)->obj[i], (s32)(*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text)->files[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            (*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text)->files[i] = DWCUtilFile_Load(sFontPaths_util_text[i], NULL, 4);
            NNS_G2dFontInitUTF16((*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text)->obj[i], (s32)(*(UnkStruct_021203a0_DWCUtilText_Init * *)&sWork_util_text)->files[i]);
        }
    }
}

#pragma thumb reset
