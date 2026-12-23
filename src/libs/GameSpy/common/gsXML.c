#include <nitro/types.h>
#include "libs/GameSpy/common/gsXML.h"

#pragma thumb on

s32 gsXmlWriterGetData(u8 *p0) {
    return *(u32 *)p0;
}

s32 gsXmlWriterGetDataLength(u8 *p0) {
    return *(u32 *)((u8 *)p0 + 0x4);
}

#pragma thumb reset

