#ifndef GAME_ENTITIES_LIGHTS_H
#define GAME_ENTITIES_LIGHTS_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct DirectionalLight DirectionalLight;
typedef struct Entity Entity;
typedef struct NameHash NameHash;
typedef struct PointLight PointLight;
typedef struct UnkHash UnkHash;
typedef struct UnkHash_02017d5c UnkHash_02017d5c;
typedef struct UnkStruct_02017dcc UnkStruct_02017dcc;

typedef enum LightMode {
    LIGHT_NONE = 0,
    LIGHT_SCENE = 1,
    LIGHT_OWN = 2
} LightMode;

struct DirectionalLight {
    /* 000 */ Entity base;
    /* 050 */ u16 colour;  /* 0x7c1f */
    /* 052 */ u16 ambient;  /* 0x3def */
};

struct PointLight {
    /* 000 */ Entity base;
    /* 050 */ u16 colour;
    /* 052 */ u8 pad_52[0x2];
    /* 054 */ fx32 innerRadius;  /* 100.0 */
    /* 058 */ fx32 outerRadius;  /* 200.0 */
};

struct UnkHash { u32 v; };

struct UnkHash_02017d5c { u32 v; };

#ifdef __cplusplus
extern "C" {
#endif

extern s32 kLightPropAmbientColour;
extern s32 kLightPropLightColour;
extern s32 kLightPropOuterRadius;
extern s32 kLightPropInnerRadius;
extern u8 data_02104490[];
extern char data_0210449c[];
extern const char data_02104538[];
extern const char data_02104544[];
extern const char data_02104550[];
extern const char data_0210455c[];
extern u32 sDirectionalLightTypeHashGuard;
extern u8 sPointLightTypeHashGuard[];
extern u8 sPointLightTypeHash[];
extern NameHash sDirectionalLightTypeHash;

s32 PointLight_Init(u8 *p0);
void PointLight_SetFixedProperty(PointLight *p, UnkHash h, u32 v);
void PointLight_SetColourProperty(PointLight *o, UnkHash_02017d5c h, u16 v);
s32 PointLight_PostInit(void);
s32 DirectionalLight_Init(s32 p0);
void DirectionalLight_Draw(void);
void DirectionalLight_SetColourProperty(DirectionalLight *p, UnkHash h, u16 v);
int DirectionalLight_PostInit(UnkStruct_02017dcc *p);
void DirectionalLight_Update(void);
void DirectionalLight_GetTypeHash(NameHash *out);
void PointLight_Update(void);
s32 PointLight_GetTypeHash(u8 *p0, s32 p1);
s32 PointLight_dtor(s32 p0);
s32 PointLight_deletingDtor(s32 p0);
s32 DirectionalLight_dtor(s32 p0);
s32 DirectionalLight_deletingDtor(s32 p0);
void __sinit_Lights_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ENTITIES_LIGHTS_H */
