#include <nitro/types.h>
#include "engine/Graphics/Ui/UiPlatform.h"
#include "engine/Graphics/Ui/UiRenderer.h"

#pragma optimize_for_size on
#pragma thumb on
void String_Concat(char *dst, const char *a, const char *b) {
    while (*a != 0) {
        *dst++ = *a++;
    }
    while (*b != 0) {
        *dst++ = *b++;
    }
    *dst = 0;
}
#pragma thumb reset
#pragma optimize_for_size reset

#pragma thumb on

void Ui_InitRenderer(void) {
    UiRenderer_Init();
}

void Ui_ShutdownRenderer(void) {
    UiRenderer_Shutdown();
}

#pragma thumb reset

