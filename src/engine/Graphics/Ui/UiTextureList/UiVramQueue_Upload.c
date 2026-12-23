// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct {
    u32 key;
    u8 *src;
    u32 addr;
    u32 size;
    u32 f10;
    u8 f14;
    u8 pad15[3];
} UnkLoad_02067848;
/* One object: a counter store and an array load of the same symbol alias, so each count store stays ahead
 * of the entry address computation (separate globals let the store sink). */
typedef struct {
    u32 plttCount;
    u32 f4;
    u32 freeCount;
    u32 texCount;
    u32 f10[3];
    u32 freeKeys[128];         /* 0x1c */
    UnkLoad_02067848 tex[128]; /* 0x21c */
    UnkLoad_02067848 pltt[1];  /* 0xe1c, real count unknown */
} UnkQueue_02067848;
extern UnkQueue_02067848 sUiVramQueue;
extern u32 sUiVramQueue_freeBuffers[]; /* sUiVramQueue.freeKeys, but only matches through its own symbol */
extern s32 sUploadEndLine;
extern "C" void GX_BeginLoadTexPltt(void);
extern "C" void GX_LoadTexPltt(const void *src, u32 addr, u32 size);
extern "C" void GX_EndLoadTexPltt(void);
extern "C" void GX_BeginLoadTex(void);
extern "C" void GX_LoadTex(const void *src, u32 addr, u32 size);
extern "C" void GX_EndLoadTex(void);
#define VCOUNT_02067848 (*(volatile u16 *)0x04000006)
#pragma thumb on
#pragma always_inline on
static inline void Release_02067848(UnkLoad_02067848 *e) {
    if (e->f14) {
        sUiVramQueue_freeBuffers[sUiVramQueue.freeCount++] = e->key;
    }
}

static inline void Upload_02067848(UnkLoad_02067848 *e) {
    GX_LoadTexPltt(e->src, e->addr, e->size);
}

extern "C" BOOL UiVramQueue_Upload(void) {
    UnkLoad_02067848 *e;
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
