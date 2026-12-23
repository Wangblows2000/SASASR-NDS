/* Internal interface between the platform modules. Game code does not include this. */
#ifndef DC_PLATFORM_H
#define DC_PLATFORM_H

#include <kos.h>
#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- registers -----------------------------------------------------------------------------
 * The game (through inlined SDK functions) writes display settings to fixed register addresses.
 * Those accesses use the DSREG* macros of dc_port.h and land in dc_reg[], plain memory that the
 * renderer reads once per frame. 0x04000000-0x04000fff is dc_reg[0..], 0x04001000- is dc_reg[0x1000..]. */
extern u8 dc_reg[0x2000];

/* --- graphics memory -----------------------------------------------------------------------
 * Main-memory copies. Writers go through GX_Load*, GXS_Load* or direct pointers from DC_VRAM(). */
extern u8 dc_vram_tex[0x80000];      /* texture images, "slot" addresses 0..7ffff */
extern u8 dc_vram_texpltt[0x20000];  /* texture palettes */
extern u8 dc_vram_bg[2][0x80000];    /* [0] main, [1] sub (first 0x20000 used) */
extern u8 dc_vram_obj[2][0x40000];
extern u16 dc_pal_bg[2][256];
extern u16 dc_pal_obj[2][256];
extern u16 dc_oam[2][512];
extern u32 dc_tex_generation;        /* +1 on every write to texture memory or palettes */

/* --- video (video.c) ------------------------------------------------------------------------ */
void dc_video_init(void);
void dc_frame_begin(void);           /* first submission of a frame opens the scene */
void dc_frame_end(void);             /* draws the 2D layers, closes the scene, waits for vblank */
extern volatile u32 dc_vblank_count;
/* Depth (1/w, larger is nearer) ranges on the PVR: 3D uses (0,1]; 2D layers use DC_Z_2D and up. */
#define DC_Z_2D 100.0f

/* --- 3D (gfx3d.c) ----------------------------------------------------------------------------- */
void gfx3d_init(void);
void gfx3d_frame_begin(void);
void gfx3d_frame_end(void);
/* Draw target in output pixels, for split screen. Default 0,0,640,480. */
void gfx3d_set_viewport(float x, float y, float w, float h);
void gfx3d_forget_range(const void *start, u32 size); /* memory with display lists is reused */

/* --- 2D (gfx2d.c) ----------------------------------------------------------------------------- */
void gfx2d_init(void);
void gfx2d_draw(void);               /* called by dc_frame_end */

/* --- sound (snd.c) ---------------------------------------------------------------------------- */
void snd_init_dc(void);
void snd_vblank(void);

/* --- input, VMU --------------------------------------------------------------------------------- */
void input_init(void);
void input_poll(void);               /* once per frame, before Pad_Update */
u16 input_ds_keys(int player);       /* held buttons in DS PAD_* bits, after the A/B and X/Y swap */
void vmu_init(void);
void vmu_frame(void);

#ifdef __cplusplus
}
#endif
#endif /* DC_PLATFORM_H */
