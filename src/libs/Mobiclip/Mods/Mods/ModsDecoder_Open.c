/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

s32 OSi_ReferSymbol();
s32 ModsDecoder_Init();

void ModsDecoder_Open(s32 p0, s32 p1, s32 p2) {
    OSi_ReferSymbol(0x2000bac);
    ModsDecoder_Init(p0, p1, p2);
}
