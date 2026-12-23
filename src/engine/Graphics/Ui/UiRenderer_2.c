#include <nitro/types.h>
#include "engine/Graphics/Ui/UiRenderer.h"

void UiRenderer_DrawMessageBox(void) {
}

s32 UiRenderer_GetLineLength(const u16 *s) {
    s32 n = 0;
    while (*s != 0 && *s != '\n') {
        n++;
        s++;
    }
    return n;
}

