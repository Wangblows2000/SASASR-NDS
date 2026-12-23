#ifndef ENGINE_GRAPHICS_UI_UIPLATFORM_H
#define ENGINE_GRAPHICS_UI_UIPLATFORM_H

#include <nitro/types.h>
#include "base.h"


#ifdef __cplusplus
extern "C" {
#endif

void String_Concat(char *dst, const char *a, const char *b);
void Ui_InitRenderer(void);
void Ui_ShutdownRenderer(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIPLATFORM_H */
