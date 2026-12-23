/* Whole track map in a corner of the picture, see platform/minimap.c. */
#ifndef DC_MINIMAP_H
#define DC_MINIMAP_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif
void dc_minimap_fit(void);              /* once per HUD update, in place of the scroll */
void dc_minimap_place(s32 *x, s32 *y);  /* fx32 map position -> fx32 sprite position */
#ifdef __cplusplus
}
#endif
#endif
