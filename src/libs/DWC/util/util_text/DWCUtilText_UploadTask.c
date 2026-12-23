#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x638];
    void *f638;         /* 0x638 */
    u8 pad63c[0x668 - 0x63c];
    void *f668;         /* 0x668 */
    u8 pad66c[0x67c - 0x66c];
    u8 f67c;            /* 0x67c */
} UnkStruct_021203a0;

extern UnkStruct_021203a0 *sWork_util_text;
extern void DC_FlushRange(void *p, u32 size);
extern void GX_LoadBG0Char(void *p, u32 off, u32 size);
extern void GXS_LoadBG0Char(void *p, u32 off, u32 size);

void DWCUtilText_UploadTask(void *task, u8 *flag) {
    if (*flag == 0) {
        return;
    }
    if (flag == &sWork_util_text->f67c) {
        DC_FlushRange(sWork_util_text->f638, 0x6000);
        GX_LoadBG0Char(sWork_util_text->f638, 0, 0x6000);
    } else {
        DC_FlushRange(sWork_util_text->f668, 0x3000);
        GXS_LoadBG0Char(sWork_util_text->f668, 0x3000, 0x3000);
    }
    *flag = 0;
}

#pragma thumb reset
