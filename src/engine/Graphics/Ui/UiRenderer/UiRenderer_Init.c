/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 UiDevice_Init();

void UiRenderer_Init(void) {
    UiDevice_Init();
}
