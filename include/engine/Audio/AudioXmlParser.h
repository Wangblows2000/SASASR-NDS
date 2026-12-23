#ifndef ENGINE_AUDIO_AUDIOXMLPARSER_H
#define ENGINE_AUDIO_AUDIOXMLPARSER_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct AudioXmlParser AudioXmlParser;
typedef struct Statics_020ebdfc Statics_020ebdfc;
typedef struct UnkParser_02056c84 UnkParser_02056c84;

#define AUDIO_XML_MAX_DEPTH 12
#define AUDIO_XML_NAME_SIZE 0x80

typedef enum AudioXmlEvent {
    XML_EVENT_0 = 0,
    XML_EVENT_1 = 1,
    XML_EVENT_START_ELEMENT = 2,
    XML_EVENT_3 = 3,
    XML_EVENT_END_ELEMENT = 4,
    XML_EVENT_ATTRIBUTE_NAME = 5,
    XML_EVENT_ATTRIBUTE_VALUE = 6
} AudioXmlEvent;

struct AudioXmlParser {
    /* 000 */ void **vtable;
    /* 004 */ char buffer [AUDIO_XML_NAME_SIZE];
    /* 084 */ s32 depth;
    /* 088 */ u32 elementCount;
    /* 08c */ char elementNames [AUDIO_XML_MAX_DEPTH][AUDIO_XML_NAME_SIZE];  /* only 20h characters are copied */
    /* 68c */ s32 elementDepths[AUDIO_XML_MAX_DEPTH];  /* 1 free */
    /* 6bc */ char attributeName [AUDIO_XML_NAME_SIZE];
};

struct Statics_020ebdfc {
    fx32 pi, two, degToRad, full;
};

#ifdef __cplusplus
extern "C" {
#endif

extern Statics_020ebdfc sAngleConstants_AudioXmlParser;
extern const char *kXmlEncodings[];
extern u8 AudioXmlParser_vtable[];
extern char data_021092ac[];
extern char data_021092b4[];
extern char data_021092b8[];
extern char data_021092c0[];
extern char data_021092cc[];

void AudioXmlParser_ctor(AudioXmlParser *o);
void AudioXmlParser_dtor(void);
s32 AudioXmlParser_deletingDtor(s32 p0);
void AudioXmlParser_dtorBase(void);
s32 AudioXmlParser_Parse(void *o, char *buf, s32 len);
char *AudioXmlParser_ParseDeclaration(void *unused, char *s, u32 len, s32 *out1, u32 *out2);
char *AudioXmlParser_ParseElements(AudioXmlParser *ctx, char *s, u32 len);
char *AudioXmlParser_ParseQuotedValue(void *self, char *start, char *end, s32 *outLen);
s32 AudioXmlParser_DispatchEvent(UnkParser_02056c84 *o, s32 type, const char *s);
s32 AudioXmlParser_GetElementName(s32 p0, s32 p1);
s32 AudioXmlParser_OnElementStart(void);
s32 AudioXmlParser_unk_02056dac(void);
s32 AudioXmlParser_OnElementEnd(void);
s32 AudioXmlParser_unk_02056db4(void);
s32 AudioXmlParser_unk_02056db8(void);
s32 AudioXmlParser_OnAttributeName(s32 p0, s32 p1);
s32 AudioXmlParser_OnAttributeValue(void);
s32 AudioXmlParser_IsElementAttribute(s32 p0, s32 p1, s32 p2);
s32 AudioXmlParser_IsElement(s32 p0, s32 p1);
s32 AudioXmlParser_IsAttribute(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_AUDIO_AUDIOXMLPARSER_H */
