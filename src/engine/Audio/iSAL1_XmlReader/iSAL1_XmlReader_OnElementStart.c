#include <nitro/types.h>

typedef struct {
    u8 pad0[0x73c];
    void *f73c;
    u8 pad740[0xc0];
    void *f800;
    void *f804;
    void *f808;
    void *f80c;
} UnkStruct_02059078;

extern char data_02109754[];
extern char data_02109764[];
extern char data_02109770[];
extern char data_02109780[];
extern char data_02109790[];
extern char data_0210979c[];
s32 AudioXmlParser_OnElementStart(UnkStruct_02059078 *o, const char *name);
s32 AudioUtil_StrCmp(const char *a, const char *b);
void *Audio_Alloc(u32 size, u32 n, u32 flag);
void *iSAL1_Group_ctor(void *p, s32 a, void *b);
void *iSAL1_ChannelData_ctorId(void *p, s32 a);

#pragma thumb on
s32 iSAL1_XmlReader_OnElementStart(UnkStruct_02059078 *o, const char *name)
{
    s32 r = AudioXmlParser_OnElementStart(o, name);
    if (r != 0) {
        return r;
    }
    if (AudioUtil_StrCmp(name, data_02109754) == 0) {
    } else if (AudioUtil_StrCmp(name, data_02109764) == 0) {
    } else if (AudioUtil_StrCmp(name, data_02109770) == 0) {
        void *p = Audio_Alloc(0x8c, 1, 0);
        if (p != NULL) {
            p = iSAL1_Group_ctor(p, 0, o->f73c);
        }
        o->f800 = p;
    } else if (AudioUtil_StrCmp(name, data_02109780) == 0) {
        void *p = Audio_Alloc(0x8c, 1, 0);
        if (p != NULL) {
            p = iSAL1_Group_ctor(p, 0, o->f73c);
        }
        o->f804 = p;
    } else if (AudioUtil_StrCmp(name, data_02109790) == 0) {
        void *p = Audio_Alloc(0x8c, 1, 0);
        if (p != NULL) {
            p = iSAL1_Group_ctor(p, 0, o->f73c);
        }
        o->f808 = p;
    } else if (AudioUtil_StrCmp(name, data_0210979c) == 0) {
        void *p = Audio_Alloc(0x60, 1, 0);
        if (p != NULL) {
            p = iSAL1_ChannelData_ctorId(p, 0);
        }
        o->f80c = p;
    }
    return 0;
}
#pragma thumb reset
