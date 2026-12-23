#ifndef ENGINE_AUDIO_ISAL1_XMLREADER_H
#define ENGINE_AUDIO_ISAL1_XMLREADER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Statics_020ebf24 Statics_020ebf24;
typedef struct UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue;
typedef struct iSAL1_AudioManager iSAL1_AudioManager;
typedef struct iSAL1_ChannelData iSAL1_ChannelData;
typedef struct iSAL1_Group iSAL1_Group;
typedef struct iSAL1_XmlReader iSAL1_XmlReader;

struct iSAL1_XmlReader {
    /* 000 */ u8 xmlBase[0x73c];  /* 000..73c base XML reader (seg19): 84 depth, 88 element count, 8c char elements[12][0x80], 68c s32 depths[12], 6bc char attribute[0x80] */
    /* 73c */ iSAL1_AudioManager *manager;
    /* 740 */ char basePath [0x40];  /* put before every "location"; only ever set to "" */
    /* 780 */ char location [0x80];  /* copy of the last XML "location" */
    /* 800 */ iSAL1_Group *outputGroup;  /* object of the open or last output_group element */
    /* 804 */ iSAL1_Group *masterGroup;  /* same for master_group */
    /* 808 */ iSAL1_Group *subGroup;  /* same for sub_group */
    /* 80c */ iSAL1_ChannelData *channelData;  /* same for channel_data; the constructor does not clear it */
};

struct Statics_020ebf24 {
    fx32 degToRad, full, two, pi;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebf24 sAngleConstants_iSAL1_XmlReader;
extern u8 iSAL1_XmlReader_vtable[];
extern char data_02109754[];
extern char data_02109764[];
extern char data_02109770[];
extern char data_02109780[];
extern char data_02109790[];
extern u8 data_0210979c[];
extern char data_021097ac[];
extern char data_021097b4[];
extern char data_021097c0[];
extern char data_021097cc[];
extern char data_021097d8[];
extern char data_021097e0[];
extern char data_021097e8[];
extern char data_021097f4[];
extern char data_021097f8[];
extern char data_02109804[];
extern char data_02109810[];
extern char data_02109818[];
extern char data_02109820[];

s32 iSAL1_XmlReader_ctor(u8 *p0, s32 p1);
s32 iSAL1_XmlReader_dtor(s32 p0);
s32 iSAL1_XmlReader_deletingDtor(s32 p0);
s32 iSAL1_XmlReader_dtorBase(s32 p0);
s32 iSAL1_XmlReader_OnElementStart(iSAL1_XmlReader *o, const char *name);
s32 iSAL1_XmlReader_unk_02059170(void);
s32 iSAL1_XmlReader_OnElementEnd(s32 p0);
s32 iSAL1_XmlReader_unk_020591b8(void);
s32 iSAL1_XmlReader_unk_020591c8(void);
s32 iSAL1_XmlReader_OnAttributeName(s32 p0, s32 p1);
s32 iSAL1_XmlReader_OnAttributeValue(UnkStruct_020591e8_iSAL1_XmlReader_OnAttributeValue *o, const char *s);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_ISAL1_XMLREADER_H */
