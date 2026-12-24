/* The track map of a race. On the DS it filled the lower screen and scrolled below the local racer.
 * Here it is a small picture in a corner, so the whole track is shown: map and icon positions are
 * scaled to fit a box of the lower screen, as large as the arena maps of the original.
 * gfx2d_layout.c takes that box to its corner of the picture. Icons keep their size. */
#include <nitro/types.h>
#include "game/HUD/MinimapBackground.h"
#include "dc_minimap.h"
#include "dc_vram.h"

/* Box on the lower screen in its pixels; the map stands at its lower right corner. */
#define BOX_RIGHT 200.0f                /* the icons need 16 pixels around it, clear of the panels (gfx2d_layout.c) */
#define BOX_BOTTOM 176.0f
#define BOX_SIZE 132.0f

static float sScale, sLeft, sTop;       /* screen = (left, top) + scale * map */

void dc_minimap_fit(void) {
    int b[4] = { 0, 0, 256, 256 };      /* until the map has been drawn once */
    float w, h;
    dc_background_bounds(1, 2, b);
    w = b[2] - b[0], h = b[3] - b[1];
    sScale = BOX_SIZE / (w > h ? w : h);
    if (sScale > 1.0f) sScale = 1.0f;
    /* The registers take a matrix with 8 bits of fraction and a whole corner: use what they hold. */
    sMinimapBgMatrix[0] = sMinimapBgMatrix[3] = (s32)(256.0f / sScale + 0.5f) << 4;
    sMinimapBgMatrix[1] = sMinimapBgMatrix[2] = 0;
    sScale = 4096.0f / sMinimapBgMatrix[0];
    sMinimapBgScroll.centreX = sMinimapBgScroll.centreY = 0;
    sMinimapBgScroll.cornerX = (s16)(b[2] * sScale - BOX_RIGHT);
    sMinimapBgScroll.cornerY = (s16)(b[3] * sScale - BOX_BOTTOM);
    sMinimapBgScroll.isDirty = 1;
    sLeft = -sMinimapBgScroll.cornerX;
    sTop = -sMinimapBgScroll.cornerY;
}

/* x, y: position as the original computes it before it subtracts the scroll of the map. */
void dc_minimap_place(s32 *x, s32 *y) {
    float mx = *x * (1.0f / 4096.0f) + 130.0f, my = *y * (1.0f / 4096.0f) + 96.0f;
    *x = (s32)((sLeft + sScale * mx) * 4096.0f);
    *y = (s32)((sTop + sScale * my + 192.0f) * 4096.0f);    /* the lower screen lies below the upper */
}
