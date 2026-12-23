/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioXmlParser_ctor();
extern u8 iSAL1_XmlReader_vtable[];

s32 iSAL1_XmlReader_ctor(u8 *p0, s32 p1) {
    AudioXmlParser_ctor();
    *(u32 *)p0 = (u32)iSAL1_XmlReader_vtable;
    *(u32 *)((u8 *)p0 + 0x73c) = p1;
    *(u8 *)((u8 *)p0 + 0x740) = 0;
    *(u32 *)((u8 *)p0 + 0x800) = 0;
    *(u32 *)((u8 *)p0 + 0x804) = 0;
    *(u32 *)((u8 *)p0 + 0x808) = 0;
    return (s32)p0;
}

#pragma thumb reset
