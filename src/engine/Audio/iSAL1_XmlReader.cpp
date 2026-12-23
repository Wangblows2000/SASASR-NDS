// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL1_XmlReader.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/AudioXmlParser.h"
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_ChannelData.h"
#include "engine/Audio/iSAL1_Group.h"
#include "engine/Audio/iSAL1_Item.h"

typedef struct Obj_02058e10 Obj_02058e10;
typedef struct UnkObj_02058258 UnkObj_02058258;

extern "C" void _ZdlPv(void *p);

#pragma thumb on

s32 iSAL1_XmlReader_ctor(u8 *p0, s32 p1) {
    ((s32 (*)(...))AudioXmlParser_ctor)(p0);
    *(u32 *)p0 = (u32)iSAL1_XmlReader_vtable;
    *(u32 *)((u8 *)p0 + 0x73c) = p1;
    *(u8 *)((u8 *)p0 + 0x740) = 0;
    *(u32 *)((u8 *)p0 + 0x800) = 0;
    *(u32 *)((u8 *)p0 + 0x804) = 0;
    *(u32 *)((u8 *)p0 + 0x808) = 0;
    return (s32)p0;
}

s32 iSAL1_XmlReader_dtor(s32 p0) {
    AudioXmlParser_dtorBase();
    return (s32)p0;
}

s32 iSAL1_XmlReader_deletingDtor(s32 p0) {
    AudioXmlParser_dtorBase();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 iSAL1_XmlReader_dtorBase(s32 p0) {
    AudioXmlParser_dtorBase();
    return (s32)p0;
}

s32 iSAL1_XmlReader_OnElementStart(iSAL1_XmlReader *o, const char *name)
{
    s32 r = ((s32 (*)(iSAL1_XmlReader *, const char *))AudioXmlParser_OnElementStart)(o, name);
    if (r != 0) {
        return r;
    }
    if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(name, data_02109754) == 0) {
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(name, data_02109764) == 0) {
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(name, data_02109770) == 0) {
        void *p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x8c, 1, 0);
        if (p != NULL) {
            p = iSAL1_Group_ctor((Obj_02058e10 *)p, 0, (s32)o->manager);
        }
        o->outputGroup = (iSAL1_Group *)p;
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(name, data_02109780) == 0) {
        void *p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x8c, 1, 0);
        if (p != NULL) {
            p = iSAL1_Group_ctor((Obj_02058e10 *)p, 0, (s32)o->manager);
        }
        o->masterGroup = (iSAL1_Group *)p;
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(name, data_02109790) == 0) {
        void *p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x8c, 1, 0);
        if (p != NULL) {
            p = iSAL1_Group_ctor((Obj_02058e10 *)p, 0, (s32)o->manager);
        }
        o->subGroup = (iSAL1_Group *)p;
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(name, (const char *)data_0210979c) == 0) {
        void *p = ((void * (*)(u32, u32, u32))Audio_Alloc)(0x60, 1, 0);
        if (p != NULL) {
            p = ((void * (*)(void *, s32))iSAL1_ChannelData_ctorId)(p, 0);
        }
        o->channelData = (iSAL1_ChannelData *)p;
    }
    return 0;
}

s32 iSAL1_XmlReader_unk_02059170(void) {
    s32 t0 = AudioXmlParser_unk_02056dac();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

s32 iSAL1_XmlReader_OnElementEnd(s32 p0) {
    s32 t0 = AudioXmlParser_OnElementEnd();
    s32 v1 = t0;
    if (t0 == 0) {
        s32 t2 = AudioXmlParser_GetElementName(p0, 0);
        s32 t3 = ((s32 (*)(...))AudioUtil_StrCmp)(data_0210979c, t2);
        if (t3 == 0) {
            iSAL1_AudioManager_AddSceneItem((UnkObj_02058258 *)*(u32 *)((u8 *)p0 + 0x73c), (void *)*(u32 *)((u8 *)p0 + 0x80c));
        }
        v1 = 0;
    }
    return v1;
}

s32 iSAL1_XmlReader_unk_020591b8(void) {
    s32 t0 = AudioXmlParser_unk_02056db4();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

s32 iSAL1_XmlReader_unk_020591c8(void) {
    s32 t0 = AudioXmlParser_unk_02056db8();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

s32 iSAL1_XmlReader_OnAttributeName(s32 p0, s32 p1) {
    s32 t0 = AudioXmlParser_OnAttributeName(p0, p1);
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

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

struct UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue {
    u8 pad0[0x73c];
    void *f73c;
    char f740[0x40];
    char f780[0x80];
    UnkNode_020591e8 *f800;
    UnkNode_020591e8 *f804;
    UnkNode_020591e8 *f808;
    UnkItem_020591e8 *f80c;
};

extern "C" {

s32 iSAL1_XmlReader_OnAttributeValue(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *o, const char *s) {
    char buf[0x80];
    s32 r;
    u32 h;

    r = ((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *))AudioXmlParser_OnAttributeValue)(o);
    if (r != 0) {
        return r;
    }
    if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109770, data_021097ac) == 1) {
        if (o->f800 != 0) {
            o->f800->v04(s);
            ((void (*)(void *, void *))iSAL1_AudioManager_AddMasterGroup)(o->f73c, o->f800);
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109780, data_021097ac) == 1) {
        if (o->f804 != 0) {
            o->f804->v04(s);
            ((void (*)(void *, void *))iSAL1_AudioManager_AddMasterGroup)(o->f73c, o->f804);
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109780, data_021097b4) == 1) {
        if (o->f804 != 0) {
            h = ((u32 (*)(const char *))Audio_HashString)(s);
            ((void (*)(void *, s32, u32))iSAL1_AudioManager_SetMasterGroupParent)(o->f73c, ((s32 (*)(void *))iSAL1_Item_GetId)(o->f804), h);
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109780, data_021097c0) == 1) {
        if (o->f804 != 0) {
            h = ((u32 (*)(const char *))Audio_HashString)(s);
            ((void (*)(void *, s32, u32))iSAL1_AudioManager_SetMasterGroupParent)(o->f73c, ((s32 (*)(void *))iSAL1_Item_GetId)(o->f804), h);
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109790, data_021097ac) == 1) {
        if (o->f808 != 0) {
            o->f808->v04(s);
            ((void (*)(void *, void *))iSAL1_AudioManager_AddSubGroup)(o->f73c, o->f808);
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109790, data_021097c0) == 1) {
        if (o->f808 != 0) {
            h = ((u32 (*)(const char *))Audio_HashString)(s);
            ((void (*)(void *, s32, u32))iSAL1_AudioManager_SetSubGroupMasterParent)(o->f73c, ((s32 (*)(void *))iSAL1_Item_GetId)(o->f808), h);
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109790, data_021097cc) == 1) {
        if (o->f808 != 0) {
            h = ((u32 (*)(const char *))Audio_HashString)(s);
            ((void (*)(void *, s32, u32))iSAL1_AudioManager_SetSubGroupParent)(o->f73c, ((s32 (*)(void *))iSAL1_Item_GetId)(o->f808), h);
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, (const char *)data_0210979c, data_021097ac) == 1) {
        o->f80c->v04(s);
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, (const char *)data_0210979c, data_021097d8) == 1) {
        if (AudioUtil_StrCaseCmp(data_021097e0, s) == 0) {
            o->f80c->f5c = 3;
        } else {
            o->f80c->f5c = 0;
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, (const char *)data_0210979c, data_021097e8) == 1) {
        if (AudioUtil_StrCaseCmp(data_021097f4, s) == 0) {
            o->f80c->f59 = 1;
        } else {
            o->f80c->f59 = 0;
        }
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, (const char *)data_0210979c, data_021097f8) == 1) {
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, (const char *)data_0210979c, data_02109804) == 1) {
        ((void (*)(char *, const char *, s32))AudioUtil_StrNCpy)(o->f780, s, 0x80);
        ((void (*)(char *))AudioUtil_StrLen)(o->f780);
        ((void (*)(char *))AudioUtil_StrLen)(o->f740);
        AudioUtil_SNPrintf(buf, 0x80, data_02109810, o->f740, o->f780);
        o->f80c->f50 = 0;
        ((void (*)(void *, void *, char *))iSAL1_AudioManager_LoadChannelData)(o->f73c, o->f80c, buf);
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, (const char *)data_0210979c, data_02109818) == 1) {
        o->f80c->f3c = ((s32 (*)(const char *))AudioUtil_ParseInt)(s);
    } else if (((s32 (*)(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, (const char *)data_0210979c, data_02109820) == 1) {
        o->f80c->f57 = s[0] != '0' ? 1 : 0;
    }
    return 0;
}
}

#pragma thumb reset

