/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioXmlParser_dtorBase();

s32 iSAL1_XmlReader_dtorBase(s32 p0) {
    AudioXmlParser_dtorBase();
    return (s32)p0;
}

#pragma thumb reset
