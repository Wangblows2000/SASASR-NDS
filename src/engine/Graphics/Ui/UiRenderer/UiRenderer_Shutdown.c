/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 UiDevice_Shutdown();

void UiRenderer_Shutdown(void) {
    UiDevice_Shutdown();
}
