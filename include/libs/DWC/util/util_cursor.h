#ifndef LIBS_DWC_UTIL_UTIL_CURSOR_H
#define LIBS_DWC_UTIL_UTIL_CURSOR_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

extern u8 kPairCells_util_cursor[][2];
extern u8 sSprites_util_cursor[];

void DWCUtilCursor_Init(void);
void DWCUtilCursor_Shutdown(void);
void DWCUtilCursor_ShowPair(int idx, int x0, int x1, int y);
void DWCUtilCursor_ShowBox(int x0, int x1, int y0, int y1);
void DWCUtilCursor_Hide(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_CURSOR_H */
