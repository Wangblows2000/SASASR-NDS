/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 UiDevice_End();

void UiRenderer_End(void) {
    UiDevice_End();
}
