#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 obj[2][8];       /* 0x000 */
    u8 pool[0x660];     /* 0x010 */
    void *queue;        /* 0x670 */
    void *files[2];     /* 0x674 */
    u8 pad67c[4];
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *sWork_util_text;
extern const char *sFontPathsKorean_util_text[];
extern const char *sFontPaths_util_text[];
extern void *DWCUtilHeap_Alloc(u32 size, s32 align);
extern void *DWCUtilStack_CreateFilled(s32 n, void *start, u32 step);
extern s32 DWCUtil_GetLanguage(void);
extern void *DWCUtilFile_Load(const char *path, u32 *outSize, s32 align);
extern void NNS_G2dFontInitUTF16(void *obj, void *data);

void DWCUtilText_Init(void) {
    s32 i;
    sWork_util_text = DWCUtilHeap_Alloc(sizeof(UnkStruct_021203a0), 4);
    sWork_util_text->queue = DWCUtilStack_CreateFilled(0x20, sWork_util_text->pool, 0x30);
    if (DWCUtil_GetLanguage() == 6) {
        for (i = 0; i < 2; i++) {
            sWork_util_text->files[i] = DWCUtilFile_Load(sFontPathsKorean_util_text[i], NULL, 4);
            NNS_G2dFontInitUTF16(sWork_util_text->obj[i], sWork_util_text->files[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            sWork_util_text->files[i] = DWCUtilFile_Load(sFontPaths_util_text[i], NULL, 4);
            NNS_G2dFontInitUTF16(sWork_util_text->obj[i], sWork_util_text->files[i]);
        }
    }
}

#pragma thumb reset
