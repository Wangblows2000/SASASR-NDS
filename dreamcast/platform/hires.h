/* Enlarged textures of the optional second disc (hires.c). */
#ifndef HIRES_H
#define HIRES_H

#include "dc_platform.h"

typedef struct {                /* one entry of a .hrp file, see tools/pack_textures.py */
    u32 key[2];
    u32 at, bytes;              /* after loading, at: address in texture memory, or see copy */
    u8 w, h, grow;              /* log2 of width, height and enlargement */
    u8 kind;                    /* TK_* */
    u8 mode;                    /* pixel format, HM_* */
    u8 copy;                    /* HIRES_*; not 0: the user puts it into texture memory with hires_upload */
    u16 skip;                   /* entries that the code book lacks at its start */
} HiresTex;
enum { HIRES_THERE, HIRES_MAIN, HIRES_DISC };       /* at: in texture memory, in main memory, in the file */
#define HM_VQ 8
#define HM_MIPMAP 16

extern bool hires_on;                           /* something is loaded; otherwise nothing below is called */

/* Key of a picture: FNV-1a, 64 bits. */
typedef struct { u32 lo, hi; } HiresKey;
void hires_begin(HiresKey *k, u32 kind, u32 format, u32 w, u32 h, u32 clear0);
void hires_add(HiresKey *k, const void *p, u32 bytes);
const HiresTex *hires_find(const HiresKey *k);
u32 hires_mode3(const HiresTex *t, pvr_ptr_t copy);     /* word of the PVR header; copy: where the user put it, or NULL */

void hires_upload(const HiresTex *t, pvr_ptr_t vram);

void hires_load_race(void);                     /* while a race loads */
void hires_drop(void);                          /* the race or the menu is over */
void hires_frame(void);                         /* once per picture */

#endif /* HIRES_H */
