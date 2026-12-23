/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 AudioXmlParser_OnElementEnd();
s32 AudioXmlParser_GetElementName();
extern u8 data_0210979c[];
s32 AudioUtil_StrCmp();
s32 iSAL1_AudioManager_AddSceneItem();

s32 iSAL1_XmlReader_OnElementEnd(s32 p0) {
    s32 t0 = AudioXmlParser_OnElementEnd();
    s32 v1 = t0;
    if (t0 == 0) {
        s32 t2 = AudioXmlParser_GetElementName(p0, 0);
        s32 t3 = AudioUtil_StrCmp(data_0210979c, t2);
        if (t3 == 0) {
            iSAL1_AudioManager_AddSceneItem(*(u32 *)((u8 *)p0 + 0x73c), *(u32 *)((u8 *)p0 + 0x80c));
        }
        v1 = 0;
    }
    return v1;
}

#pragma thumb reset
