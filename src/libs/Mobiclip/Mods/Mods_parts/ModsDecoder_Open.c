#include <nitro/types.h>
#include "libs/Mobiclip/Mods/Mods.h"
#include "libs/Mobiclip/Mods/ModsDecoder.h"
#include "libs/NitroSDK/init/crt0.h"

typedef struct UnkStream_0205f710 UnkStream_0205f710;
typedef struct UnkStruct_0205f710_ModsDecoder_Init UnkStruct_0205f710_ModsDecoder_Init;

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

BOOL ModsDecoder_Open(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())OSi_ReferSymbol)(0x2000bac);
    return ModsDecoder_Init((UnkStruct_0205f710_ModsDecoder_Init *)p0, (UnkStream_0205f710 *)p1, p2);
}
