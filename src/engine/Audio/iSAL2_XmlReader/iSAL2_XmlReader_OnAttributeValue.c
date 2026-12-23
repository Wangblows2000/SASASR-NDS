// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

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

typedef struct {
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
} UnkStruct_0205ae00;

extern "C" {
extern char data_02109e4c[];
extern char data_02109e70[];
extern char data_02109e80[];
extern char data_02109e8c[];
extern char data_02109e98[];
extern char data_02109ea4[];
extern char data_02109eac[];
extern char data_02109eb0[];
extern char data_02109eb8[];
extern char data_02109ec0[];
extern char data_02109ec8[];
extern char data_02109ed0[];
extern char data_02109edc[];
extern char data_02109ee4[];
extern char data_02109eec[];
extern char data_02109ef8[];
extern char data_02109efc[];
extern char data_02109f08[];
extern char data_02109f0c[];
extern char data_02109f10[];
extern char data_02109f14[];
extern char data_02109f1c[];
extern char data_02109f20[];
extern char data_02109f24[];
extern char data_02109f2c[];
extern char data_02109f30[];
extern char data_02109f34[];
extern char data_02109f40[];
extern char data_02109f48[];
extern char data_02109f54[];
extern char data_02109f64[];
extern char data_02109f6c[];
extern char data_02109f74[];
extern char data_02109f7c[];
extern char data_02109f84[];
extern char data_02109f8c[];
extern char data_02109f94[];
extern char data_02109f9c[];
extern char data_02109fa4[];
extern char data_02109fb0[];
extern char data_02109fb8[];
extern char data_02109fc0[];
extern char data_02109fc8[];
extern char data_02109fd0[];
extern char data_02109fd8[];
extern char data_02109fe4[];
extern char data_02109ff0[];
extern char data_02109ffc[];
extern char data_0210a008[];
extern char data_0210a014[];
extern char data_0210a01c[];
extern char data_0210a02c[];
extern char data_0210a038[];
extern char data_0210a044[];
extern char data_0210a050[];
extern char data_0210a05c[];
extern char data_0210a064[];
extern char data_0210a070[];
extern char data_0210a07c[];
extern char data_0210a08c[];
extern char data_0210a09c[];
extern s32 gChannelDataTypeId;

extern s32 sRandomType;             /* randomisation type being parsed */
extern s32 sParameterIndex;             /* parameter index being parsed */
extern s32 data_02118b50;             /* construction guards */
extern UnkFx_0205ae00 sMinDistance;             /* minmax: minimum */
extern s32 data_02118b58;
extern s32 data_02118b5c;
extern s32 sPositionGuard;
extern s32 data_02118b64;
extern UnkVec_0205ae00 sPosition; /* position being parsed */

s32 iSAL1_XmlReader_OnAttributeValue(UnkStruct_0205ae00 *o, const char *s);
s32 AudioXmlParser_IsElementAttribute(UnkStruct_0205ae00 *o, const char *a, const char *b);
s32 AudioXmlParser_IsElement(UnkStruct_0205ae00 *o, const char *a);
s32 AudioXmlParser_IsAttribute(UnkStruct_0205ae00 *o, const char *a);
const char *AudioXmlParser_GetElementName(UnkStruct_0205ae00 *o, s32 depth);
s32 Audio_HashString(const char *s);
void *iSAL1_AudioManager_FindGroup(void *m, s32 id);
void *iSAL1_AudioManager_FindSceneItemByName(void *m, const char *name);
void *iSAL1_AudioManager_FindSceneItem(void *m, s32 id);
s32 iSAL1_Item_GetTypeId(void *e);
s32 iSAL1_PlaybackItem_SetGroup(void *n, void *group);
s32 iSAL1_PlaybackItem_SetChannelData(void *n, void *data);
s32 iSAL1_PlaybackItem_SetPlaybackType(void *n, s32 type);
s32 iSAL2_Noise_SetTimerInterval(void *n, s32 interval);
s32 iSAL2_Noise_SetTimerEnabled(void *n, s32 enable);
s32 AudioUtil_ParseInt(const char *s);
void AudioUtil_ParseFixed(UnkFx_0205ae00 *out, const char *s);
s32 AudioUtil_StrCmp(const char *a, const char *b);
s32 AudioUtil_StrCaseCmp(const char *a, const char *b);
s32 iSAL2_SounderGroup_AddEntry(void *n, void *data, u32 pos);
s32 *iSAL2_SounderGroup_FindEntry(void *n, void *key);

static inline UnkFx_0205ae00 UnkParse_0205ae00(const char *s) {
    UnkFx_0205ae00 f;
    AudioUtil_ParseFixed(&f, s);
    return f;
}

s32 iSAL2_XmlReader_OnAttributeValue(UnkStruct_0205ae00 *o, const char *s) {
    s32 b;
    UnkNode_0205ae00 *n;
    s32 r = iSAL1_XmlReader_OnAttributeValue(o, s);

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
        if (AudioXmlParser_IsElementAttribute(o, data_02109eac, data_02109eb0) == 1) {
            n->v04(s);
        } else if (AudioXmlParser_IsElementAttribute(o, data_02109eb8, data_02109eb0) == 1) {
            void *g = iSAL1_AudioManager_FindGroup(o->f73c, Audio_HashString(s));
            if (g != 0) {
                iSAL1_PlaybackItem_SetGroup(n, g);
            }
        } else if (AudioXmlParser_IsElement(o, data_02109ec0) == 1) {
            if (AudioXmlParser_IsAttribute(o, data_02109ec8) == 1) {
                b = 1;
                if (s[0] == '0') {
                    b = 0;
                }
                iSAL2_Noise_SetTimerEnabled(n, b);
            } else if (AudioXmlParser_IsAttribute(o, data_02109ed0) == 1) {
                iSAL2_Noise_SetTimerInterval(n, AudioUtil_ParseInt(s));
            }
        } else if (AudioXmlParser_IsElementAttribute(o, data_02109edc, data_02109ee4)) {
            n->v06(AudioUtil_ParseInt(s));
        } else if (AudioXmlParser_IsElementAttribute(o, data_02109eec, data_02109ee4)) {
            n->v07(UnkParse_0205ae00(s));
        } else if (AudioXmlParser_IsElementAttribute(o, data_02109ef8, data_02109ee4)) {
            n->v09(UnkParse_0205ae00(s));
        } else if (AudioXmlParser_IsElement(o, data_02109efc)) {
            if (!(sPositionGuard & 1)) {
                sPosition.x = 0;
                sPosition.y = 0;
                sPosition.z = 0;
                sPositionGuard |= 1;
            }
            if (AudioXmlParser_IsAttribute(o, data_02109f08)) {
                sPosition.x = UnkParse_0205ae00(s);
            } else if (AudioXmlParser_IsAttribute(o, data_02109f0c)) {
                sPosition.y = UnkParse_0205ae00(s);
            } else if (AudioXmlParser_IsAttribute(o, data_02109f10)) {
                sPosition.z = UnkParse_0205ae00(s);
                n->v08(UnkVec_0205ae00(sPosition), UnkVec_0205ae00(0, 0, 0));
            }
        } else if (AudioXmlParser_IsElement(o, data_02109f14)) {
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
            if (AudioXmlParser_IsAttribute(o, data_02109f1c)) {
                sMinDistance = UnkParse_0205ae00(s);
            }
            if (AudioXmlParser_IsAttribute(o, data_02109f20)) {
                max = UnkParse_0205ae00(s).v;
                n->v0b(UnkFx_0205ae00(sMinDistance), UnkFx_0205ae00(max));
            }
        } else if (AudioXmlParser_IsElementAttribute(o, data_02109f24, data_02109ee4)) {
            if (AudioUtil_StrCaseCmp(s, data_02109f2c) == 0) {
                iSAL1_PlaybackItem_SetPlaybackType(n, 0);
            } else if (AudioUtil_StrCaseCmp(s, data_02109f30) == 0) {
                iSAL1_PlaybackItem_SetPlaybackType(n, 1);
            } else if (AudioUtil_StrCaseCmp(s, data_02109f34) == 0) {
                iSAL1_PlaybackItem_SetPlaybackType(n, 2);
            }
        } else if (AudioXmlParser_IsElementAttribute(o, data_02109f40, data_02109ee4)) {
            b = 1;
            if (s[0] == '0') {
                b = 0;
            }
            n->v18(b);
        } else if (AudioXmlParser_IsElement(o, data_02109f48)) {
            if (AudioUtil_StrCmp(data_02109f54, AudioXmlParser_GetElementName(o, -1)) != 0) {
                if (AudioXmlParser_IsAttribute(o, data_02109f64)) {
                    sParameterIndex = AudioUtil_ParseInt(s);
                } else if (AudioXmlParser_IsAttribute(o, data_02109ee4)) {
                    UnkFx_0205ae00 value;
                    AudioUtil_ParseFixed(&value, s);
                    n->v19(sParameterIndex - 1, UnkFx_0205ae00(value));
                }
            }
        } else if (AudioXmlParser_IsElement(o, data_02109f6c)) {
            if (o->f810 != 0 && AudioUtil_StrCmp(data_02109e70, AudioXmlParser_GetElementName(o, -1)) == 0) {
                if (!(data_02118b5c & 1)) {
                    data_02118b5c |= 1;
                }
                if (!(data_02118b64 & 1)) {
                    data_02118b64 |= 1;
                }
                if (AudioXmlParser_IsAttribute(o, data_02109f24)) {
                    if (AudioUtil_StrCaseCmp(s, data_02109f74) == 0) {
                        sRandomType = 0;
                    } else if (AudioUtil_StrCaseCmp(s, data_02109f7c) == 0) {
                        sRandomType = 1;
                    } else if (AudioUtil_StrCaseCmp(s, data_02109ef8) == 0) {
                        sRandomType = 2;
                    } else if (AudioUtil_StrCaseCmp(s, data_02109f84) == 0) {
                        sRandomType = 3;
                    }
                } else if (AudioXmlParser_IsAttribute(o, data_02109f8c)) {
                    o->f838[sRandomType] = s[0] != '0' ? 1 : 0;
                } else if (AudioXmlParser_IsAttribute(o, data_02109f1c)) {
                    o->f818[sRandomType] = UnkParse_0205ae00(s);
                } else if (AudioXmlParser_IsAttribute(o, data_02109f20)) {
                    o->f828[sRandomType] = UnkParse_0205ae00(s);
                }
            }
        } else if (AudioXmlParser_IsElement(o, data_02109e80)) {
            if (o->f810 != 0 && AudioXmlParser_IsAttribute(o, data_02109eb0)) {
                void *d = iSAL1_AudioManager_FindSceneItemByName(o->f73c, s);
                if (d != 0 && iSAL1_Item_GetTypeId(d) == gChannelDataTypeId) {
                    iSAL1_PlaybackItem_SetChannelData(o->f810, d);
                }
            }
        } else if (AudioXmlParser_IsElement(o, data_02109e8c)) {
            if (o->f814 != 0) {
                if (AudioXmlParser_IsAttribute(o, data_02109ee4)) {
                    if (AudioUtil_StrCmp(data_02109f94, s) == 0) {
                        o->f8cc = 0;
                    } else if (AudioUtil_StrCmp(data_02109f9c, s) == 0) {
                        o->f8cc = 1;
                    } else if (AudioUtil_StrCmp(data_02109fa4, s) == 0) {
                        o->f8cc = 2;
                    } else if (AudioUtil_StrCmp(data_02109fb0, s) == 0) {
                        o->f8cc = 5;
                    } else if (AudioUtil_StrCmp(data_02109fb8, s) == 0) {
                        o->f8cc = 3;
                    } else if (AudioUtil_StrCmp(data_02109fc0, s) == 0) {
                        o->f8cc = 4;
                    }
                }
                if (o->f8cc == 1) {
                    if (AudioXmlParser_IsAttribute(o, data_02109f24)) {
                        if (AudioUtil_StrCmp(data_02109fc8, s) == 0) {
                            o->f8d4 = 1;
                        } else if (AudioUtil_StrCmp(data_02109fd0, s) == 0) {
                            o->f8d4 = 0;
                        }
                    } else if (AudioXmlParser_IsAttribute(o, data_02109fd8)) {
                        o->f8d8 = s[0] != '0' ? 1 : 0;
                    } else if (AudioXmlParser_IsAttribute(o, data_02109fe4)) {
                        o->f8d9 = AudioUtil_ParseInt(s);
                    }
                } else if (o->f8cc == 2) {
                    if (AudioXmlParser_IsAttribute(o, data_02109ff0)) {
                        o->f8da = s[0] != '0' ? 1 : 0;
                    }
                } else if (o->f8cc == 0) {
                    if (AudioXmlParser_IsAttribute(o, data_02109f1c)) {
                        o->f8dc = UnkParse_0205ae00(s);
                    } else if (AudioXmlParser_IsAttribute(o, data_02109f20)) {
                        o->f8e0 = UnkParse_0205ae00(s);
                    } else if (AudioXmlParser_IsAttribute(o, data_02109ffc)) {
                        o->f8e4 = AudioUtil_ParseInt(s);
                    }
                } else if (o->f8cc == 5) {
                    if (AudioXmlParser_IsAttribute(o, data_0210a008)) {
                        if (AudioUtil_StrCmp(data_0210a014, s) == 0) {
                            o->f914 = 1;
                        } else if (AudioUtil_StrCmp(data_02109f64, s) == 0) {
                            o->f914 = 0;
                        }
                    } else if (AudioXmlParser_IsAttribute(o, data_02109ffc)) {
                        o->f918 = AudioUtil_ParseInt(s);
                    }
                } else if (o->f8cc == 3) {
                    /* no parameters */
                } else if (o->f8cc == 4) {
                    /* no parameters */
                }
            }
        } else if (AudioXmlParser_IsElementAttribute(o, data_02109e4c, data_02109eb0)) {
            if (o->f814 != 0 && AudioUtil_StrCmp(data_0210a01c, AudioXmlParser_GetElementName(o, -1)) == 0) {
                o->f8d0 = iSAL1_AudioManager_FindSceneItem(o->f73c, Audio_HashString(s));
                if (o->f8d0 != 0) {
                    iSAL2_SounderGroup_AddEntry(o->f814, o->f8d0, 0x7fffffff);
                }
            }
        } else if (AudioXmlParser_IsElementAttribute(o, data_02109f84, data_0210a02c)) {
            if (o->f814 != 0 && AudioUtil_StrCmp(data_02109e4c, AudioXmlParser_GetElementName(o, -1)) == 0 && o->f8d0 != 0) {
                s32 *e = iSAL2_SounderGroup_FindEntry(o->f814, o->f8d0);
                if (e != 0) {
                    *e = AudioUtil_ParseInt(s);
                }
            }
        } else if (AudioXmlParser_IsElement(o, data_02109ea4)) {
            if (AudioXmlParser_IsAttribute(o, data_0210a038)) {
                o->f8e8 = s[0] != '0' ? 1 : 0;
            } else if (AudioXmlParser_IsAttribute(o, data_0210a044)) {
                o->f8ec = UnkParse_0205ae00(s);
            }
            o->f910 = 0;
        } else if (AudioXmlParser_IsElement(o, data_02109e98)) {
            if (AudioXmlParser_IsAttribute(o, data_02109efc)) {
                o->f8f0[o->f910] = AudioUtil_ParseInt(s) << 12;
            } else if (AudioXmlParser_IsAttribute(o, data_0210a050)) {
                o->f900[o->f910] = UnkParse_0205ae00(s);
            }
        } else if (AudioXmlParser_IsElement(o, data_0210a05c)) {
        } else if (AudioXmlParser_IsElement(o, data_0210a064)) {
        } else if (AudioXmlParser_IsElement(o, data_0210a070)) {
        } else if (AudioXmlParser_IsElement(o, data_0210a07c)) {
        } else if (AudioXmlParser_IsElement(o, data_02109f6c)) {
        } else if (AudioXmlParser_IsElement(o, data_0210a08c)) {
        } else if (AudioXmlParser_IsElement(o, data_02109f64)) {
        } else if (AudioXmlParser_IsElement(o, data_0210a09c)) {
        }
    }
    return 0;
}
}

#pragma thumb reset
