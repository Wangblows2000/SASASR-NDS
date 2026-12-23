// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkNode_020591e8 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(const char *s);
};

struct UnkItem_020591e8 : UnkNode_020591e8 {
    u8 pad4[0x38];
    s32 f3c;
    u8 pad40[0x10];
    s32 f50;
    u8 pad54[3];
    u8 f57;
    u8 pad58;
    u8 f59;
    u8 pad5a[2];
    u8 f5c;
};

typedef struct {
    u8 pad0[0x73c];
    void *f73c;
    char f740[0x40];
    char f780[0x80];
    UnkNode_020591e8 *f800;
    UnkNode_020591e8 *f804;
    UnkNode_020591e8 *f808;
    UnkItem_020591e8 *f80c;
} UnkStruct_020591e8;

extern "C" {
extern char data_021097ac[];
extern char data_02109770[];
extern char data_02109780[];
extern char data_021097b4[];
extern char data_021097c0[];
extern char data_02109790[];
extern char data_021097cc[];
extern char data_0210979c[];
extern char data_021097d8[];
extern char data_021097e0[];
extern char data_021097e8[];
extern char data_021097f4[];
extern char data_021097f8[];
extern char data_02109804[];
extern char data_02109810[];
extern char data_02109818[];
extern char data_02109820[];

s32 AudioXmlParser_OnAttributeValue(UnkStruct_020591e8 *o);
s32 AudioXmlParser_IsElementAttribute(UnkStruct_020591e8 *o, const char *a, const char *b);
void iSAL1_AudioManager_AddMasterGroup(void *m, void *p);
void iSAL1_AudioManager_AddSubGroup(void *m, void *p);
void iSAL1_AudioManager_SetMasterGroupParent(void *m, s32 id, u32 h);
void iSAL1_AudioManager_SetSubGroupMasterParent(void *m, s32 id, u32 h);
void iSAL1_AudioManager_SetSubGroupParent(void *m, s32 id, u32 h);
u32 Audio_HashString(const char *s);
s32 iSAL1_Item_GetId(void *e);
s32 AudioUtil_StrCaseCmp(const char *a, const char *b);
void AudioUtil_StrNCpy(char *dst, const char *src, s32 n);
void AudioUtil_StrLen(char *s);
void AudioUtil_SNPrintf(char *buf, s32 n, const char *fmt, ...);
void iSAL1_AudioManager_LoadChannelData(void *m, void *p, char *buf);
s32 AudioUtil_ParseInt(const char *s);

s32 iSAL1_XmlReader_OnAttributeValue(UnkStruct_020591e8 *o, const char *s) {
    char buf[0x80];
    s32 r;
    u32 h;

    r = AudioXmlParser_OnAttributeValue(o);
    if (r != 0) {
        return r;
    }
    if (AudioXmlParser_IsElementAttribute(o, data_02109770, data_021097ac) == 1) {
        if (o->f800 != 0) {
            o->f800->v04(s);
            iSAL1_AudioManager_AddMasterGroup(o->f73c, o->f800);
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_02109780, data_021097ac) == 1) {
        if (o->f804 != 0) {
            o->f804->v04(s);
            iSAL1_AudioManager_AddMasterGroup(o->f73c, o->f804);
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_02109780, data_021097b4) == 1) {
        if (o->f804 != 0) {
            h = Audio_HashString(s);
            iSAL1_AudioManager_SetMasterGroupParent(o->f73c, iSAL1_Item_GetId(o->f804), h);
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_02109780, data_021097c0) == 1) {
        if (o->f804 != 0) {
            h = Audio_HashString(s);
            iSAL1_AudioManager_SetMasterGroupParent(o->f73c, iSAL1_Item_GetId(o->f804), h);
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_02109790, data_021097ac) == 1) {
        if (o->f808 != 0) {
            o->f808->v04(s);
            iSAL1_AudioManager_AddSubGroup(o->f73c, o->f808);
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_02109790, data_021097c0) == 1) {
        if (o->f808 != 0) {
            h = Audio_HashString(s);
            iSAL1_AudioManager_SetSubGroupMasterParent(o->f73c, iSAL1_Item_GetId(o->f808), h);
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_02109790, data_021097cc) == 1) {
        if (o->f808 != 0) {
            h = Audio_HashString(s);
            iSAL1_AudioManager_SetSubGroupParent(o->f73c, iSAL1_Item_GetId(o->f808), h);
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_0210979c, data_021097ac) == 1) {
        o->f80c->v04(s);
    } else if (AudioXmlParser_IsElementAttribute(o, data_0210979c, data_021097d8) == 1) {
        if (AudioUtil_StrCaseCmp(data_021097e0, s) == 0) {
            o->f80c->f5c = 3;
        } else {
            o->f80c->f5c = 0;
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_0210979c, data_021097e8) == 1) {
        if (AudioUtil_StrCaseCmp(data_021097f4, s) == 0) {
            o->f80c->f59 = 1;
        } else {
            o->f80c->f59 = 0;
        }
    } else if (AudioXmlParser_IsElementAttribute(o, data_0210979c, data_021097f8) == 1) {
    } else if (AudioXmlParser_IsElementAttribute(o, data_0210979c, data_02109804) == 1) {
        AudioUtil_StrNCpy(o->f780, s, 0x80);
        AudioUtil_StrLen(o->f780);
        AudioUtil_StrLen(o->f740);
        AudioUtil_SNPrintf(buf, 0x80, data_02109810, o->f740, o->f780);
        o->f80c->f50 = 0;
        iSAL1_AudioManager_LoadChannelData(o->f73c, o->f80c, buf);
    } else if (AudioXmlParser_IsElementAttribute(o, data_0210979c, data_02109818) == 1) {
        o->f80c->f3c = AudioUtil_ParseInt(s);
    } else if (AudioXmlParser_IsElementAttribute(o, data_0210979c, data_02109820) == 1) {
        o->f80c->f57 = s[0] != '0' ? 1 : 0;
    }
    return 0;
}
}

#pragma thumb reset
