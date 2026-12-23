// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Graphics/Ui/UiTextureList.h"
#include "libs/NitroSDK/gx/gx_load3d.h"
#include "libs/NitroSDK/os/os_system.h"

#pragma optimize_for_size on
#pragma thumb on
extern "C" BOOL UiVramQueue_IsTextureQueued(u32 key) {
    u32 old = OS_DisableInterrupts();
    BOOL found = FALSE;
    u32 i;
    for (i = 0; i < ((u32 *)&sUiVramQueue)[3] && !found; i++) {
        if (key == sUiVramQueue_textures[i].vramKey) {
            found = TRUE;
        }
    }
    OS_RestoreInterrupts(old);
    return found;
}

extern "C" BOOL UiVramQueue_IsPaletteQueued(u32 key) {
    u32 old = OS_DisableInterrupts();
    BOOL found = FALSE;
    u32 i;
    for (i = 0; i < ((u32 *)&sUiVramQueue)[0] && !found; i++) {
        if (key == sUiVramQueue_palettes[i].vramKey) {
            found = TRUE;
        }
    }
    OS_RestoreInterrupts(old);
    return found;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

s32 UiVramQueue_IsEmpty(void) {
    if (*(u32 *)((u8 *)((u8 *)&sUiVramQueue) + 0xc) == 0) {
        if (*(u32 *)((u8 *)&sUiVramQueue) == 0) {
            return 1;
        }
    }
    return 0;
}

#pragma thumb reset

#pragma optimize_for_size on
#define VCOUNT_02067848 (*(volatile u16 *)DSREG(0x04000006))
#pragma thumb on
#pragma always_inline on
static inline void Release_02067848(UiVramUpload *e) {
    if (e->freeAfter) {
        sUiVramQueue_freeBuffers[sUiVramQueue.freeCount++] = (u32)e->buffer;
    }
}

static inline void Upload_02067848(UiVramUpload *e) {
    GX_LoadTexPltt(e->src, e->addr, e->size);
}

extern "C" BOOL UiVramQueue_Upload(void) {
    UiVramUpload *e;
    u32 sz;
    if (sUiVramQueue.texCount == 0 && sUiVramQueue.plttCount == 0) {
        return TRUE;
    }
    if (sUiVramQueue.plttCount != 0 && VCOUNT_02067848 < sUploadEndLine) {
        GX_BeginLoadTexPltt();
        while (sUiVramQueue.plttCount != 0) {
            if (VCOUNT_02067848 >= sUploadEndLine) {
                break;
            }
            Upload_02067848(&sUiVramQueue.pltt[--sUiVramQueue.plttCount]);
            Release_02067848(&sUiVramQueue.pltt[sUiVramQueue.plttCount]);
        }
        GX_EndLoadTexPltt();
    }
    if (sUiVramQueue.texCount != 0 && VCOUNT_02067848 < sUploadEndLine) {
        GX_BeginLoadTex();
        while (sUiVramQueue.texCount != 0) {
            if (VCOUNT_02067848 >= sUploadEndLine) {
                break;
            }
            e = &sUiVramQueue.tex[sUiVramQueue.texCount - 1];
            while ((sz = e->size) != 0) {
                if (VCOUNT_02067848 >= sUploadEndLine) {
                    break;
                }
                if (sz > 0x800) {
                    sz = 0x800;
                }
                GX_LoadTex(e->src, e->addr, sz);
                e->size -= sz;
                if (e->size != 0) {
                    e->src += sz;
                    e->addr += sz;
                }
            }
            if (sz == 0) {
                Release_02067848(&sUiVramQueue.tex[--sUiVramQueue.texCount]);
            }
        }
        GX_EndLoadTex();
    }
    if (sUiVramQueue.texCount == 0 && sUiVramQueue.plttCount == 0) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
#pragma optimize_for_size reset
#pragma always_inline reset

