/* PVR start-up, frame begin and end, vertical blank counter.
 *
 * Lists: the DS draws opaque polygons first and then translucent polygons in the order of
 * submission (the game selects manual sorting in SWAP_BUFFERS). The PVR does the same when the
 * automatic sorting of the translucent list is off, so that is the mode used here: it keeps the
 * order the game chose and costs less than per-pixel sorting. All lists are collected in main
 * memory (KOS vertex DMA mode), so the order of submission between lists is free.
 *
 * The PVR works on tiles of 32 lines, and it can keep polygons out of whole tiles without cost. With the
 * picture in the lines 16 to 495 of a frame buffer of 512 lines the edge between the two views of a split screen
 * lies between two tiles, and nothing has to be clipped there. */
#include "gfx3d.h"
#include "dc_notice.h"
#include <arch/timer.h>
#include <dc/asic.h>
#include <kos/dbglog.h>
#include <kos/genwait.h>
#include <string.h>

/* Bytes per frame for each list, and the part of it that 3D may not use (left for gfx2d). The
 * two views of a race on the grid need about 500 KB of opaque polygons. */
static const struct { pvr_list_t list; u32 size, reserve; } kLists[GL_COUNT] = {
    [GL_OP] = { PVR_LIST_OP_POLY, 640 * 1024, 16 * 1024 },
    [GL_PT] = { PVR_LIST_PT_POLY, 320 * 1024, 32 * 1024 },
    [GL_TR] = { PVR_LIST_TR_POLY, 256 * 1024, 80 * 1024 },
};

GfxOut gfx_out[GL_COUNT];
bool dc_frame_open;
u32 dc_frame_number = 2;
volatile u32 dc_vblank_count;
volatile u32 dc_frame_end_us;       /* work at the end of the last frame, read by MainLoop_RunFrame */

/* The part of each of the two vertex buffers that 3D polygons fill, for frames without new ones. */
static struct { u8 *start; u32 size; } sDrawn[2][GL_COUNT];
static u32 sBuffer;                 /* buffer being filled */
static bool sVideoReady;

u32 dc_list_most[GL_COUNT];         /* most bytes of 3D polygons in one frame, for tests */

/* A full list loses polygons; the test tools look for this message. */
static void check_list(int i) {
    static bool said[GL_COUNT];
    u32 size = sDrawn[sBuffer][i].size;
    if (size > dc_list_most[i]) dc_list_most[i] = size;
    if (said[i] || gfx_out[i].p + 4 * 32 <= gfx_out[i].end) return;
    said[i] = true;
    dbglog(DBG_WARNING, "vertex list %d full: polygons are missing\n", i);
}

#define R_SWAP R32(0x540)
#define SHOWS_3D() ((R32(0x000) & 0x108) == 0x108)      /* layer 0 is on and shows the 3D picture */

static void on_vblank(uint32_t code, void *data) {
    (void)code; (void)data;
    dc_vblank_count++;
    genwait_wake_all((void *)&dc_vblank_count);
    thd_schedule(true);     /* or the main thread would go on only at the next timer tick, up to 10 ms later */
}

/* KOS wakes who waits in pvr_wait_render_done, but that thread too would go on only at the next tick. */
static asic_evt_handler_entry_t sRenderDone;

static void on_render_done(uint32_t code, void *data) {
    (void)data;
    sRenderDone.hdl(code, sRenderDone.data);
    thd_schedule(true);
}

/* Linked in place of vid_set_start, which pvr_init and KOS's page flip call: the first visible line. */
void __real_vid_set_start(uint32_t base);
void __wrap_vid_set_start(uint32_t base) { __real_vid_set_start(base + GFX_TOP * 640 * 2); }

static void wait_vblank(void) {
    int old = irq_disable();
    u32 c = dc_vblank_count;
    while (dc_vblank_count == c) genwait_wait((void *)&dc_vblank_count, "vblank", 0);
    irq_restore(old);
}

static u8 *sLists[GL_COUNT];            /* the vertex buffers, two for each list */

/* Linked in place of dma_map_src, which writes the data cache back before a transfer. KOS does it
 * through the address array of the cache when the transfer is long; here each line is written back by itself. A line
 * that stayed behind would send the PVR what was in memory before, and that can stop it for good. */
dma_addr_t __real_dma_map_src(const void *ptr, size_t len);
dma_addr_t __wrap_dma_map_src(const void *ptr, size_t len) {
    const u8 *p = ptr;
    for (int i = 0; i < GL_COUNT; i++) {
        if (p < sLists[i] || p >= sLists[i] + kLists[i].size * 2) continue;
        for (const u8 *q = (const u8 *)((uintptr_t)p & ~31u); q < p + len; q += 32) arch_dcache_wback_line(q);
        return hw_to_dma_addr((uintptr_t)p);
    }
    return __real_dma_map_src(ptr, len);
}

void dc_video_init(void) {
    if (sVideoReady) return;
    /* The generic mode picks VGA, or NTSC interlaced timing for RGB and composite cables. */
    vid_set_mode(DM_640x480, PM_RGB565);
    pvr_init_params_t params = {
        .opb_sizes = { PVR_BINSIZE_32, PVR_BINSIZE_0, PVR_BINSIZE_32, PVR_BINSIZE_0, PVR_BINSIZE_16 },
        .vertex_buf_size = 1216 * 1024,      /* room for all lists when they are full */
        .dma_enabled = 1,
        .autosort_disabled = 1,
        .opb_overflow_count = 2,
    };
    vid_mode->height = 480 + 2 * GFX_TOP;       /* KOS takes the size of its buffers from here */
    if (pvr_init(&params) < 0) arch_panic("pvr_init failed");
    vid_mode->height = 480;
    for (int i = 0; i < GL_COUNT; i++) {
        void *buf = memalign(32, kLists[i].size * 2);
        if (!buf) arch_panic("no memory for vertex buffers");
        sLists[i] = buf;
        pvr_set_vertbuf(kLists[i].list, buf, kLists[i].size * 2);
    }
    pvr_set_zclip(1e-10f);              /* the background plane lies behind everything */
    PVR_SET(PVR_PT_ALPHA_REF, 0x80);
    pvr_set_bg_color(0, 0, 0);
    vblank_handler_add(on_vblank, NULL);
    sRenderDone = asic_evt_set_handler(ASIC_EVT_PVR_RENDERDONE_TSP, on_render_done, NULL);
    sVideoReady = true;
}

/* Opens the scene and takes over KOS's position in the vertex buffers. */
static void open_scene(void) {
    dc_frame_open = true;
    pvr_scene_begin();
    for (int i = 0; i < GL_COUNT; i++) {
        u8 *base = pvr_vertbuf_tail(kLists[i].list);
        sDrawn[sBuffer][i].start = base;
        gfx_out[i].p = base;
        gfx_out[i].end = base + kLists[i].size - kLists[i].reserve;
    }
}

/* Call before texture memory last drawn from two frames ago is freed or written again. The PVR has finished
 * that picture when it has taken the next one; only when that one still waits, a heavy picture is being drawn. */
void dc_wait_render(void) {
    static u32 done;
    if (done == dc_frame_number) return;
    done = dc_frame_number;
    if (pvr_check_ready() < 0) pvr_wait_render_done();
}

void dc_frame_begin(void) {
    if (dc_frame_open) return;
    open_scene();
    gfx3d_frame_begin();
}

/* No new 3D picture: the DS keeps showing the last one below the 2D layers. */
static void repeat_picture(void) {
    open_scene();
    gfx3d_tex_frame_begin();
    gfx3d_tex_keep();
    for (int i = 0; i < GL_COUNT; i++) {
        u32 n = sDrawn[sBuffer ^ 1][i].size;
        if (n) memcpy(gfx_out[i].p, sDrawn[sBuffer ^ 1][i].start, n);
        gfx_out[i].p += n;
    }
}

void dc_frame_end(void) {
    float r, g, b;
    u32 start = (u32)timer_us_gettime64();
    if (!dc_frame_open && R_SWAP == 0 && SHOWS_3D()) {
        repeat_picture();
    } else {
        dc_frame_begin();
        gfx3d_frame_end();
    }
    R_SWAP = 0;
    static u32 reported;
    if (gfx3d_list_full & ~reported) {
        reported |= gfx3d_list_full;
        dbglog(DBG_WARNING, "3D: no room for polygons in lists %lx\n", gfx3d_list_full);
    }
    for (int i = 0; i < GL_COUNT; i++) {
        sDrawn[sBuffer][i].size = gfx_out[i].p - sDrawn[sBuffer][i].start;
        check_list(i);
        pvr_vertbuf_written(kLists[i].list, sDrawn[sBuffer][i].size);
    }
    gfx2d_draw();
    notice_draw();
    gfx3d_background(&r, &g, &b);
    pvr_set_bg_color(r, g, b);
    gfx3d_apply_fog();
    pvr_scene_finish();
    sBuffer ^= 1;
    dc_frame_open = false;
    dc_frame_number++;
    dc_frame_end_us = (u32)timer_us_gettime64() - start;
    wait_vblank();
}
