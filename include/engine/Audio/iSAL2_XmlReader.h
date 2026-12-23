#ifndef ENGINE_AUDIO_ISAL2_XMLREADER_H
#define ENGINE_AUDIO_ISAL2_XMLREADER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Audio/iSAL1_XmlReader.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebfe4 Statics_020ebfe4;
typedef struct UnkStruct_0205aa14 UnkStruct_0205aa14;
typedef struct UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue;
typedef struct iSAL1_XmlReader iSAL1_XmlReader;
typedef struct iSAL2_Noise iSAL2_Noise;
typedef struct iSAL2_Sounder iSAL2_Sounder;
typedef struct iSAL2_SounderGroup iSAL2_SounderGroup;
typedef struct iSAL2_XmlReader iSAL2_XmlReader;

struct iSAL2_XmlReader {
    /* 000 */ iSAL1_XmlReader base;
    /* 810 */ iSAL2_Sounder *sounder;  /* element being read, NULL outside */
    /* 814 */ iSAL2_SounderGroup *sounderGroup;
    /* 818 */ fx32 randomMin[4];  /* iSALRandomType; XML random/min */
    /* 828 */ fx32 randomMax[4];  /* XML random/max */
    /* 838 */ u8 randomEnabled[4];  /* XML random/enabled */
    /* 83c */ u8 unk_83c[0x90];
    /* 8cc */ s32 perfType;  /* iSALPerfType, default RANDOM */
    /* 8d0 */ iSAL2_Noise *entrySounder;  /* sounder of the current sounder_list entry */
    /* 8d4 */ s32 randomMode;  /* iSALRandomMode, default shuffle */
    /* 8d8 */ u8 noRepeat;
    /* 8d9 */ u8 probability;  /* percent, default 100 */
    /* 8da */ u8 resetOnStop;  /* default 1 */
    /* 8db */ u8 pad_8db;
    /* 8dc */ fx32 xfadeMin;  /* default 0 */
    /* 8e0 */ fx32 xfadeMax;  /* default 1000.0 */
    /* 8e4 */ s32 xfadeParamIndex;
    /* 8e8 */ u8 usePitch;  /* XML xfade/use_pitch, default 1 */
    /* 8e9 */ u8 pad_8e9[3];
    /* 8ec */ fx32 pitchBase;  /* XML xfade/pitch_base, default 1000.0 */
    /* 8f0 */ fx32 xfadePositions[4];  /* XML xfade_entry/position */
    /* 900 */ fx32 xfadeLevels[4];  /* XML xfade_entry/attenuation: 0 silent .. 1.0 full */
    /* 910 */ u32 xfadeEntryIndex;  /* 0..3 */
    /* 914 */ s32 indexType;  /* iSALIndexType */
    /* 918 */ s32 indexParamIndex;
};

struct Statics_020ebfe4 {
    fx32 pi, full, degToRad, two;
};

struct UnkStruct_0205aa14 {
    void *vtbl;
    u8 pad4[0x810 - 4];
    u32 f810;
    u32 f814;
    u32 f818[4];
    u32 f828[4];
    u8 f838[4];
    u8 pad83c[0x8d0 - 0x83c];
    u32 f8d0;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 gChannelDataTypeId;
extern Statics_020ebfe4 sAngleConstants_iSAL2_XmlReader;
extern u8 iSAL2_XmlReader_vtable[];
extern char data_02109e4c[];
extern char data_02109e54[];
extern char data_02109e60[];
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
extern s32 sRandomType;
extern s32 sParameterIndex;
extern s32 data_02118b50;
extern s32 data_02118b58;
extern s32 data_02118b5c;
extern s32 sPositionGuard;
extern s32 data_02118b64;

UnkStruct_0205aa14 *iSAL2_XmlReader_ctor(UnkStruct_0205aa14 *p, s32 manager);
s32 iSAL2_XmlReader_dtor(s32 p0);
s32 iSAL2_XmlReader_deletingDtor(s32 p0);
s32 iSAL2_XmlReader_OnElementStart(iSAL2_XmlReader *p, const char *s);
s32 iSAL2_XmlReader_unk_0205ab14(void);
s32 iSAL2_XmlReader_OnElementEnd(iSAL2_XmlReader *o);
s32 iSAL2_XmlReader_unk_0205add0(void);
s32 iSAL2_XmlReader_unk_0205ade0(void);
s32 iSAL2_XmlReader_OnAttributeName(s32 p0, s32 p1);
s32 iSAL2_XmlReader_OnAttributeValue(UnkStruct_0205ae00_iSAL2_XmlReader_OnAttributeValue *o, const char *s);
void iSAL2_XmlReader_ResetGroupParams(iSAL2_XmlReader *p);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL2_XMLREADER_H */
