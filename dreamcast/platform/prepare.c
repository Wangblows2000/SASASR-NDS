/* Work that the drawing would do when it meets something for the first time, done while the game loads. A list
 * of 16 KB takes half a vertical blank to compile and a texture up to a quarter, so a new part of a track
 * or the first item would make a single slow picture. */
#include "gfx3d.h"
#include "hires.h"

#define KEEP_MAIN (1024u * 1024)        /* bytes that stay free for what the race itself allocates */
#define KEEP_VIDEO (768u * 1024)

typedef struct { u8 pad[0x4b8]; u32 size, list[1]; } Geometry;     /* ModelGeometry */
typedef struct { const void *vtable; u8 pad[0x1c]; Geometry *geometry; } Model;     /* ModelData */
typedef struct { s32 count, capacity; struct { u32 key; Model *asset; } *entries; } Cache;     /* AssetCache */

extern const u8 ModelData_vtable[];
extern Cache *gAssetCache;

/* At the end of Race_Init: all models are loaded, and their lists name the textures. */
void dc_prepare_models(void) {
    u32 start = (u32)timer_ms_gettime64(), models = 0;
    gfx3d_tex_check();
    hires_load_race();
    for (s32 i = 0; gAssetCache && i < gAssetCache->count; i++) {
        const Model *m = gAssetCache->entries[i].asset;
        if (!m || m->vtable != ModelData_vtable || !m->geometry) continue;
        gfx3d_dl_prepare(m->geometry->list, m->geometry->size, KEEP_MAIN, KEEP_VIDEO);
        models++;
    }
    dbglog(DBG_INFO, "prepared %lu models in %lu ms, free: main %lu KB, video %lu KB\n", models,
           (u32)timer_ms_gettime64() - start, dc_memory_free() / 1024, (u32)pvr_mem_available() / 1024);
}
