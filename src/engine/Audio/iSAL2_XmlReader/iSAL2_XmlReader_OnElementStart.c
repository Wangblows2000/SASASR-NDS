#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x73c];
    u32 f73c;
    u8 pad740[0x810 - 0x740];
    void *f810;
    void *f814;
} UnkStruct_0205aa78;

extern char data_02109e4c[];
extern char data_02109e54[];
extern char data_02109e60[];

s32 iSAL1_XmlReader_OnElementStart(UnkStruct_0205aa78 *p, const char *s);
s32 AudioUtil_StrCmp(const char *a, const char *b);
const char *AudioXmlParser_GetElementName(UnkStruct_0205aa78 *p, s32 i);
void *Audio_Alloc(u32 size, u32 a, u32 b);
void *iSAL2_Sounder_ctor(void *o, u32 a, u32 b);
void *iSAL2_SounderGroup_ctor(void *o, u32 a, u32 b);
void iSAL2_XmlReader_ResetGroupParams(UnkStruct_0205aa78 *p);

s32 iSAL2_XmlReader_OnElementStart(UnkStruct_0205aa78 *p, const char *s) {
    void *o;
    s32 r = iSAL1_XmlReader_OnElementStart(p, s);
    if (r != 0) {
        return r;
    }
    if (AudioUtil_StrCmp(s, data_02109e4c) == 0) {
        if (AudioUtil_StrCmp(data_02109e54, AudioXmlParser_GetElementName(p, -1)) == 0) {
            o = Audio_Alloc(0xdc, 1, 0);
            if (o != NULL) {
                o = iSAL2_Sounder_ctor(o, 0, p->f73c);
            }
            p->f810 = o;
        }
    } else if (AudioUtil_StrCmp(s, data_02109e60) == 0) {
        o = Audio_Alloc(0xd0, 1, 0);
        if (o != NULL) {
            o = iSAL2_SounderGroup_ctor(o, 0, p->f73c);
        }
        p->f814 = o;
        iSAL2_XmlReader_ResetGroupParams(p);
    }
    return 0;
}

#pragma thumb reset
