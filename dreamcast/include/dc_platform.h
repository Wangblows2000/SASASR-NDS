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
extern u8 dc_vram_bg[2][0x20000];    /* [0] main, [1] sub */
extern u8 dc_vram_obj[2][0x8000];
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

/* --- start-up messages (boot.c) ---------------------------------------------------------------- */
void dc_boot_begin(void);
void dc_boot_step(const char *name); /* what is started next */
void dc_boot_alive(void);            /* there is a reason to show no new picture */

/* --- 3D (gfx3d.c) ----------------------------------------------------------------------------- */
void gfx3d_init(void);
void gfx3d_frame_begin(void);
void gfx3d_frame_end(void);
/* Draw target in output pixels, for split screen. Default 0,0,640,480. */
void gfx3d_set_viewport(float x, float y, float w, float h);
void gfx3d_forget_range(const void *start, u32 size); /* memory with display lists is reused */

/* --- 2D (gfx2d.c) ----------------------------------------------------------------------------- */
void gfx2d_init(void);
void gfx2d_forget(void);             /* makes all textures again at their next use */
void gfx2d_draw(void);               /* called by dc_frame_end */

/* --- sound (snd.c) ---------------------------------------------------------------------------- */
void snd_init_dc(void);
void snd_vblank(void);
u32 dc_memory_free(void);                             /* os.c: bytes of main memory, without small pieces */

/* --- files (fs.c) ------------------------------------------------------------------------------- */
typedef struct {
    s32 id;                          /* -1: not open */
    u32 pos, size;                   /* pos may be set directly */
} DcFile;
bool dc_file_open(DcFile *f, const char *path);       /* path below the data directory */
u32 dc_file_read(DcFile *f, void *dst, u32 len);
bool dc_file_sectors(const char *path, u32 *first, u32 *end);
bool dc_files_keep(u32 first, u32 end);               /* these sectors go to main memory */
void dc_files_keep_frame(void);
bool dc_files_drop(void);
void voices_frame(void);                              /* voices.c */
bool dc_file_read_last(DcFile *f, void *dst);    /* the whole file; no thread can use the disc afterwards */

/* What keeps the disc from being read; notice.c tells the player. */
enum { DISC_OK, DISC_OPEN, DISC_ERROR };
int dc_disc_trouble(void);

/* --- movie (movie.c) ---------------------------------------------------------------------------- */
bool dc_movie_is_open(void);

/* --- input, VMU --------------------------------------------------------------------------------- */
void input_init(void);
void input_poll(void);               /* once per frame, before Pad_Update */
u16 input_ds_keys(int player);       /* held buttons in DS PAD_* bits, after the A/B and X/Y swap */
void input_analog(int player, int *x, int *y); /* stick, -127..127, right and down positive */
bool input_connected(int player);
maple_device_t *input_pad(int player); /* its controller, NULL = none */
void input_hold(bool on);            /* the game sees no buttons; those held at the end count again after release */
u16 input_pressed(void);             /* buttons that went down in this frame, also while the game is held */
u16 input_pressed_by(int player);
bool input_reset_requested(void);    /* A + B + X + Y + Start, once per press */
void vmu_screen_init(void);          /* vmu.c; KallistiOS itself has a function vmu_init */
void vmu_frame(void);

/* --- save data on the memory card (save.c) -------------------------------------------------------- */
enum { SAVE_OK, SAVE_WRITING, SAVE_NO_CARD, SAVE_FULL, SAVE_OTHER, SAVE_DAMAGED, SAVE_UNFORMATTED,
       SAVE_ERROR };
void save_init(void);                /* loads the save; before the game starts, after the file system */
void save_load(void);                /* again, when a card has come before the start */
int save_status(void);
const char *save_status_text(int status); /* for the log */
int save_event(int *a, int *b);      /* NoticeId for the player and its numbers, once */
int save_event_waiting(void);
void save_answer(int notice, bool yes);
bool save_flush(void);               /* writes the last changes now; true while it is not finished */

/* --- messages (notice.c, dc_notice.h) and restart (os.c) --------------------------------------------- */
bool notice_at_title(void);
void notice_finish_saving(void);     /* waits for save_flush with a picture on the screen */
void dc_soft_reset(void) __attribute__((noreturn)); /* back to the title; from the title to the console's menu */
bool dc_was_restarted(void);         /* true once after a restart */
void dc_skip_intro(void);            /* input.c: presses the button until the title is there */
void snd_mute(bool on);              /* snd.c */
void snd_halt(void);

#ifdef __cplusplus
}
#endif
#endif /* DC_PLATFORM_H */
