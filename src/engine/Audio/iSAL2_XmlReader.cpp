// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL2_XmlReader.h"
#include "engine/Audio/AudioHash.h"
#include "engine/Audio/AudioMemory.h"
#include "engine/Audio/AudioUtil.h"
#include "engine/Audio/AudioXmlParser.h"
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/iSAL1_PlaybackItem.h"
#include "engine/Audio/iSAL1_XmlReader.h"
#include "engine/Audio/iSAL2_Noise.h"
#include "engine/Audio/iSAL2_Sounder.h"
#include "engine/Audio/iSAL2_SounderGroup.h"

typedef struct UnkObj_02058258 UnkObj_02058258;
typedef struct UnkVal_0205ab24 UnkVal_0205ab24;

struct UnkVal_0205ab24 {
    s32 f0;
    s32 f4;
    s32 f8;
};

extern "C" void _ZdlPv(void *p);

#pragma thumb on

UnkStruct_0205aa14 *iSAL2_XmlReader_ctor(UnkStruct_0205aa14 *p, s32 manager) {
    s32 i;
    iSAL1_XmlReader_ctor((u8 *)p, manager);
    p->vtbl = iSAL2_XmlReader_vtable;
    p->f810 = 0;
    p->f814 = 0;
    p->f8d0 = 0;
    for (i = 0; i < 4; i++) {
        p->f818[i] = 0;
        p->f828[i] = 0;
        p->f838[i] = 0;
    }
    return p;
}

s32 iSAL2_XmlReader_dtor(s32 p0) {
    ((s32 (*)(...))iSAL1_XmlReader_dtorBase)(p0);
    return (s32)p0;
}

s32 iSAL2_XmlReader_deletingDtor(s32 p0) {
    ((s32 (*)(...))iSAL1_XmlReader_dtorBase)(p0);
    _ZdlPv((void *)p0);
    return (s32)p0;
}

s32 iSAL2_XmlReader_OnElementStart(iSAL2_XmlReader *p, const char *s) {
    void *o;
    s32 r = iSAL1_XmlReader_OnElementStart((iSAL1_XmlReader *)p, s);
    if (r != 0) {
        return r;
    }
    if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(s, data_02109e4c) == 0) {
        if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e54, (const char *)AudioXmlParser_GetElementName((s32)p, -1)) == 0) {
            o = ((void * (*)(u32, u32, u32))Audio_Alloc)(0xdc, 1, 0);
            if (o != NULL) {
                o = ((void * (*)(void *, u32, u32))iSAL2_Sounder_ctor)(o, 0, (u32)p->base.manager);
            }
            p->sounder = (iSAL2_Sounder *)o;
        }
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(s, data_02109e60) == 0) {
        o = ((void * (*)(u32, u32, u32))Audio_Alloc)(0xd0, 1, 0);
        if (o != NULL) {
            o = ((void * (*)(void *, u32, u32))iSAL2_SounderGroup_ctor)(o, 0, (u32)p->base.manager);
        }
        p->sounderGroup = (iSAL2_SounderGroup *)o;
        iSAL2_XmlReader_ResetGroupParams(p);
    }
    return 0;
}

s32 iSAL2_XmlReader_unk_0205ab14(void) {
    s32 t0 = iSAL1_XmlReader_unk_02059170();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

s32 iSAL2_XmlReader_OnElementEnd(iSAL2_XmlReader *o)
{
    s32 r;
    s32 flags;

    r = iSAL1_XmlReader_OnElementEnd((s32)o);
    if (r != 0) {
        return r;
    }
    flags = 0;
    if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e4c, (const char *)AudioXmlParser_GetElementName((s32)o, 0)) == 0) {
        if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e54, (const char *)AudioXmlParser_GetElementName((s32)o, -1)) == 0) {
            iSAL1_AudioManager_AddSceneItem((UnkObj_02058258 *)o->base.manager, o->sounder);
            o->sounder = 0;
        }
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e60, (const char *)AudioXmlParser_GetElementName((s32)o, 0)) == 0) {
        iSAL1_AudioManager_AddSceneItem((UnkObj_02058258 *)o->base.manager, o->sounderGroup);
        o->sounderGroup = 0;
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e70, (const char *)AudioXmlParser_GetElementName((s32)o, 0)) == 0) {
        if (o->sounder != 0) {
            iSAL2_Sounder_SetRandomVolume((u8 *)o->sounder, o->randomMin[0], o->randomMax[0]);
            if (o->randomEnabled[0]) {
                flags |= 1;
            }
            {
                s32 b, a;
                a = o->randomMax[3];
                b = o->randomMin[3];
                iSAL2_Sounder_SetRandomDelay((s32)o->sounder, (u8 *)&b, (u8 *)&a);
            }
            if (o->randomEnabled[3]) {
                flags |= 8;
            }
            {
                s32 b, a;
                a = o->randomMax[2];
                b = o->randomMin[2];
                iSAL2_Sounder_SetRandomPan((s32)o->sounder, (u8 *)&b, (u8 *)&a);
            }
            if (o->randomEnabled[2]) {
                flags |= 4;
            }
            {
                s32 b, a;
                a = o->randomMax[1];
                b = o->randomMin[1];
                iSAL2_Sounder_SetRandomFreq((s32)o->sounder, (u8 *)&b, (u8 *)&a);
            }
            if (o->randomEnabled[1]) {
                flags |= 2;
            }
            iSAL2_Sounder_SetRandomFlags((s32)o->sounder, flags);
        }
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e80, (const char *)AudioXmlParser_GetElementName((s32)o, 0)) == 0) {
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e8c, (const char *)AudioXmlParser_GetElementName((s32)o, 0)) == 0) {
        if (o->sounderGroup != 0) {
            UnkVal_0205ab24 *v;
            iSAL2_SounderGroup_SetPerfType((UnkStruct_0205c5c0 *)o->sounderGroup, o->perfType);
            v = (UnkVal_0205ab24 *)iSAL2_SounderGroup_GetPerfParams((s32)o->sounderGroup);
            switch (o->perfType) {
            case 5:
                v->f0 = o->indexType;
                v->f4 = o->indexParamIndex;
                break;
            case 1:
                ((u8 *)v)[8] = o->noRepeat;
                v->f0 = o->randomMode;
                ((u8 *)v)[9] = o->probability;
                break;
            case 2:
                ((u8 *)v)[4] = o->resetOnStop;
                break;
            case 0:
                v->f0 = o->xfadeMin;
                v->f4 = o->xfadeMax;
                v->f8 = o->xfadeParamIndex;
                break;
            case 3:
            case 4:
                break;
            }
        }
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e98, (const char *)AudioXmlParser_GetElementName((s32)o, 0)) == 0) {
        if (++o->xfadeEntryIndex >= 4) {
            o->xfadeEntryIndex = 3;
        }
    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109ea4, (const char *)AudioXmlParser_GetElementName((s32)o, 0)) == 0) {
        if (o->sounderGroup != 0) {
            iSALGroupEntry *e = iSAL2_SounderGroup_FindEntry((UnkStruct_0205d2ec *)o->sounderGroup, (void *)(s32)o->entrySounder);
            if (e != 0) {
                e->usePitch = o->usePitch;
                e->pitchBase = o->pitchBase;
                for (; flags < 4; flags++) {
                    e->u.xfade.levels[flags] = o->xfadeLevels[flags];
                    e->u.xfade.positions[flags] = o->xfadePositions[flags];
                }
            }
        }
    }
    return 0;
}

s32 iSAL2_XmlReader_unk_0205add0(void) {
    s32 t0 = iSAL1_XmlReader_unk_020591b8();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

s32 iSAL2_XmlReader_unk_0205ade0(void) {
    s32 t0 = iSAL1_XmlReader_unk_020591c8();
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

s32 iSAL2_XmlReader_OnAttributeName(s32 p0, s32 p1) {
    s32 t0 = iSAL1_XmlReader_OnAttributeName(p0, p1);
    s32 v1 = t0;
    if (t0 == 0) {
        v1 = 0;
    }
    return v1;
}

struct UnkFx_0205ae00 {
    s32 v;
    UnkFx_0205ae00() {}
    UnkFx_0205ae00(s32 x) : v(x) {}
    UnkFx_0205ae00(const UnkFx_0205ae00 &o) : v(o.v) {}
};

struct UnkVec_0205ae00 {
    UnkFx_0205ae00 x;
    UnkFx_0205ae00 y;
    UnkFx_0205ae00 z;
    UnkVec_0205ae00() {}
    UnkVec_0205ae00(s32 a, s32 b, s32 c) : x(a), y(b), z(c) {}
    UnkVec_0205ae00(const UnkVec_0205ae00 &v) : x(v.x), y(v.y), z(v.z) {}
};

struct UnkNode_0205ae00 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(const char *s);
    virtual void v05();
    virtual void v06(u16 volume);
    virtual void v07(const UnkFx_0205ae00 &freq);
    virtual void v08(const UnkVec_0205ae00 &pos, const UnkVec_0205ae00 &vel);
    virtual void v09(const UnkFx_0205ae00 &pan);
    virtual void v0a();
    virtual void v0b(const UnkFx_0205ae00 &min, const UnkFx_0205ae00 &max);
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18(s32 loop);
    virtual void v19(s32 index, const UnkFx_0205ae00 &value);
};

struct UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue {
    u8 pad0[0x73c];
    void *f73c;
    u8 pad740[0xd0];
    UnkNode_0205ae00 *f810;
    UnkNode_0205ae00 *f814;
    UnkFx_0205ae00 f818[4];
    UnkFx_0205ae00 f828[4];
    u8 f838[4];
    u8 pad83c[0x90];
    s32 f8cc;
    void *f8d0;
    s32 f8d4;
    u8 f8d8;
    u8 f8d9;
    u8 f8da;
    u8 pad8db;
    UnkFx_0205ae00 f8dc;
    UnkFx_0205ae00 f8e0;
    s32 f8e4;
    u8 f8e8;
    u8 pad8e9[3];
    UnkFx_0205ae00 f8ec;
    s32 f8f0[4];
    UnkFx_0205ae00 f900[4];
    s32 f910;
    s32 f914;
    s32 f918;
};

extern "C" {

extern UnkFx_0205ae00 sMinDistance;             /* minmax: minimum */
extern UnkVec_0205ae00 sPosition; /* position being parsed */

static inline UnkFx_0205ae00 UnkParse_0205ae00(const char *s) {
    UnkFx_0205ae00 f;
    AudioUtil_ParseFixed((s32 *)&f, s);
    return f;
}

s32 iSAL2_XmlReader_OnAttributeValue(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *o, const char *s) {
    s32 b;
    UnkNode_0205ae00 *n;
    s32 r = ((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))iSAL1_XmlReader_OnAttributeValue)(o, s);

    if (r != 0) {
        return r;
    }
    n = 0;
    if (o->f810 != 0) {
        n = o->f810;
    } else if (o->f814 != 0) {
        n = o->f814;
    }
    if (n != 0) {
        if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109eac, data_02109eb0) == 1) {
            n->v04(s);
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109eb8, data_02109eb0) == 1) {
            void *g = ((void * (*)(void *, s32))iSAL1_AudioManager_FindGroup)(o->f73c, ((s32 (*)(const char *))Audio_HashString)(s));
            if (g != 0) {
                ((s32 (*)(void *, void *))iSAL1_PlaybackItem_SetGroup)(n, g);
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109ec0) == 1) {
            if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109ec8) == 1) {
                b = 1;
                if (s[0] == '0') {
                    b = 0;
                }
                ((s32 (*)(void *, s32))iSAL2_Noise_SetTimerEnabled)(n, b);
            } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109ed0) == 1) {
                ((s32 (*)(void *, s32))iSAL2_Noise_SetTimerInterval)(n, ((s32 (*)(const char *))AudioUtil_ParseInt)(s));
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109edc, data_02109ee4)) {
            n->v06(((s32 (*)(const char *))AudioUtil_ParseInt)(s));
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109eec, data_02109ee4)) {
            n->v07(UnkParse_0205ae00(s));
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109ef8, data_02109ee4)) {
            n->v09(UnkParse_0205ae00(s));
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109efc)) {
            if (!(sPositionGuard & 1)) {
                sPosition.x = 0;
                sPosition.y = 0;
                sPosition.z = 0;
                sPositionGuard |= 1;
            }
            if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f08)) {
                sPosition.x = UnkParse_0205ae00(s);
            } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f0c)) {
                sPosition.y = UnkParse_0205ae00(s);
            } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f10)) {
                sPosition.z = UnkParse_0205ae00(s);
                n->v08(UnkVec_0205ae00(sPosition), UnkVec_0205ae00(0, 0, 0));
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109f14)) {
            /* Must stay a function-local static: it is always written before it is
             * read, so the compiler promotes it to a register. That promotion
             * changes how constants are reused in the whole function. The object
             * still carries an unreferenced 4-byte .bss for it, which the
             * linker script does not place. */
            static s32 max;
            if (!(data_02118b58 & 1)) {
                data_02118b58 |= 1;
            }
            if (!(data_02118b50 & 1)) {
                data_02118b50 |= 1;
            }
            if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f1c)) {
                sMinDistance = UnkParse_0205ae00(s);
            }
            if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f20)) {
                max = UnkParse_0205ae00(s).v;
                n->v0b(UnkFx_0205ae00(sMinDistance), UnkFx_0205ae00(max));
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109f24, data_02109ee4)) {
            if (AudioUtil_StrCaseCmp(s, data_02109f2c) == 0) {
                ((s32 (*)(void *, s32))iSAL1_PlaybackItem_SetPlaybackType)(n, 0);
            } else if (AudioUtil_StrCaseCmp(s, data_02109f30) == 0) {
                ((s32 (*)(void *, s32))iSAL1_PlaybackItem_SetPlaybackType)(n, 1);
            } else if (AudioUtil_StrCaseCmp(s, data_02109f34) == 0) {
                ((s32 (*)(void *, s32))iSAL1_PlaybackItem_SetPlaybackType)(n, 2);
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109f40, data_02109ee4)) {
            b = 1;
            if (s[0] == '0') {
                b = 0;
            }
            n->v18(b);
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109f48)) {
            if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109f54, (const char *)AudioXmlParser_GetElementName((s32)o, -1)) != 0) {
                if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f64)) {
                    sParameterIndex = ((s32 (*)(const char *))AudioUtil_ParseInt)(s);
                } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109ee4)) {
                    UnkFx_0205ae00 value;
                    AudioUtil_ParseFixed((s32 *)&value, s);
                    n->v19(sParameterIndex - 1, UnkFx_0205ae00(value));
                }
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109f6c)) {
            if (o->f810 != 0 && ((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e70, (const char *)AudioXmlParser_GetElementName((s32)o, -1)) == 0) {
                if (!(data_02118b5c & 1)) {
                    data_02118b5c |= 1;
                }
                if (!(data_02118b64 & 1)) {
                    data_02118b64 |= 1;
                }
                if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f24)) {
                    if (AudioUtil_StrCaseCmp(s, data_02109f74) == 0) {
                        sRandomType = 0;
                    } else if (AudioUtil_StrCaseCmp(s, data_02109f7c) == 0) {
                        sRandomType = 1;
                    } else if (AudioUtil_StrCaseCmp(s, data_02109ef8) == 0) {
                        sRandomType = 2;
                    } else if (AudioUtil_StrCaseCmp(s, data_02109f84) == 0) {
                        sRandomType = 3;
                    }
                } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f8c)) {
                    o->f838[sRandomType] = s[0] != '0' ? 1 : 0;
                } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f1c)) {
                    o->f818[sRandomType] = UnkParse_0205ae00(s);
                } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f20)) {
                    o->f828[sRandomType] = UnkParse_0205ae00(s);
                }
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109e80)) {
            if (o->f810 != 0 && ((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109eb0)) {
                void *d = ((void * (*)(void *, const char *))iSAL1_AudioManager_FindSceneItemByName)(o->f73c, s);
                if (d != 0 && ((s32 (*)(void *))iSAL1_Item_GetTypeId)(d) == gChannelDataTypeId) {
                    ((s32 (*)(void *, void *))iSAL1_PlaybackItem_SetChannelData)(o->f810, d);
                }
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109e8c)) {
            if (o->f814 != 0) {
                if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109ee4)) {
                    if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109f94, s) == 0) {
                        o->f8cc = 0;
                    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109f9c, s) == 0) {
                        o->f8cc = 1;
                    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109fa4, s) == 0) {
                        o->f8cc = 2;
                    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109fb0, s) == 0) {
                        o->f8cc = 5;
                    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109fb8, s) == 0) {
                        o->f8cc = 3;
                    } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109fc0, s) == 0) {
                        o->f8cc = 4;
                    }
                }
                if (o->f8cc == 1) {
                    if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f24)) {
                        if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109fc8, s) == 0) {
                            o->f8d4 = 1;
                        } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109fd0, s) == 0) {
                            o->f8d4 = 0;
                        }
                    } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109fd8)) {
                        o->f8d8 = s[0] != '0' ? 1 : 0;
                    } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109fe4)) {
                        o->f8d9 = ((s32 (*)(const char *))AudioUtil_ParseInt)(s);
                    }
                } else if (o->f8cc == 2) {
                    if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109ff0)) {
                        o->f8da = s[0] != '0' ? 1 : 0;
                    }
                } else if (o->f8cc == 0) {
                    if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f1c)) {
                        o->f8dc = UnkParse_0205ae00(s);
                    } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109f20)) {
                        o->f8e0 = UnkParse_0205ae00(s);
                    } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109ffc)) {
                        o->f8e4 = ((s32 (*)(const char *))AudioUtil_ParseInt)(s);
                    }
                } else if (o->f8cc == 5) {
                    if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_0210a008)) {
                        if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_0210a014, s) == 0) {
                            o->f914 = 1;
                        } else if (((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109f64, s) == 0) {
                            o->f914 = 0;
                        }
                    } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109ffc)) {
                        o->f918 = ((s32 (*)(const char *))AudioUtil_ParseInt)(s);
                    }
                } else if (o->f8cc == 3) {
                    /* no parameters */
                } else if (o->f8cc == 4) {
                    /* no parameters */
                }
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109e4c, data_02109eb0)) {
            if (o->f814 != 0 && ((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_0210a01c, (const char *)AudioXmlParser_GetElementName((s32)o, -1)) == 0) {
                o->f8d0 = ((void * (*)(void *, s32))iSAL1_AudioManager_FindSceneItem)(o->f73c, ((s32 (*)(const char *))Audio_HashString)(s));
                if (o->f8d0 != 0) {
                    ((s32 (*)(void *, void *, u32))iSAL2_SounderGroup_AddEntry)(o->f814, o->f8d0, 0x7fffffff);
                }
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *, const char *))AudioXmlParser_IsElementAttribute)(o, data_02109f84, data_0210a02c)) {
            if (o->f814 != 0 && ((s32 (*)(const char *, const char *))AudioUtil_StrCmp)(data_02109e4c, (const char *)AudioXmlParser_GetElementName((s32)o, -1)) == 0 && o->f8d0 != 0) {
                s32 *e = ((s32 * (*)(void *, void *))iSAL2_SounderGroup_FindEntry)(o->f814, o->f8d0);
                if (e != 0) {
                    *e = ((s32 (*)(const char *))AudioUtil_ParseInt)(s);
                }
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109ea4)) {
            if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_0210a038)) {
                o->f8e8 = s[0] != '0' ? 1 : 0;
            } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_0210a044)) {
                o->f8ec = UnkParse_0205ae00(s);
            }
            o->f910 = 0;
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109e98)) {
            if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_02109efc)) {
                o->f8f0[o->f910] = ((s32 (*)(const char *))AudioUtil_ParseInt)(s) << 12;
            } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsAttribute)(o, data_0210a050)) {
                o->f900[o->f910] = UnkParse_0205ae00(s);
            }
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_0210a05c)) {
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_0210a064)) {
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_0210a070)) {
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_0210a07c)) {
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109f6c)) {
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_0210a08c)) {
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_02109f64)) {
        } else if (((s32 (*)(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *, const char *))AudioXmlParser_IsElement)(o, data_0210a09c)) {
        }
    }
    return 0;
}
}

void iSAL2_XmlReader_ResetGroupParams(iSAL2_XmlReader *p) {
    s32 i;
    p->perfType = 1;
    p->entrySounder = 0;
    p->randomMode = 1;
    p->noRepeat = 0;
    p->probability = 100;
    p->resetOnStop = 1;
    p->xfadeMin = 0;
    p->xfadeMax = 0x3e8000;
    p->xfadeParamIndex = 0;
    p->usePitch = 1;
    p->pitchBase = 0x3e8000;
    for (i = 0; i < 4; i++) {
        p->xfadeLevels[0] = i * 0x3e8000;
        if (i == 0 || i == 3) {
            p->xfadeEntryIndex = 0;
        } else {
            p->xfadeEntryIndex = 0x1000;
        }
    }
    p->xfadeEntryIndex = 0;
    p->indexType = 0;
    p->indexParamIndex = 0;
}

#pragma thumb reset

