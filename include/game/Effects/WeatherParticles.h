#ifndef GAME_EFFECTS_WEATHERPARTICLES_H
#define GAME_EFFECTS_WEATHERPARTICLES_H

#include <nitro/types.h>
#include "base.h"
#include "game/types.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Cols_0203bb9c Cols_0203bb9c;
typedef struct Obj_0203bb9c Obj_0203bb9c;
typedef struct Part_0203bb9c Part_0203bb9c;
typedef struct SVec_0203b9e0 SVec_0203b9e0;
typedef struct Texture Texture;
typedef struct UnkStruct_0203b9e0 UnkStruct_0203b9e0;
typedef struct VecFx32 VecFx32;
typedef struct WeatherParticleParams WeatherParticleParams;
typedef struct WeatherParticles WeatherParticles;

struct WeatherParticleParams {
    /* 000 */ fx32 distanceAhead;
    /* 004 */ fx32 distanceUp;
    /* 008 */ fx32 cameraMoveScale;
    /* 00c */ fx32 width;
    /* 010 */ fx32 height;
};

struct WeatherParticles {
    /* 000 */ void *unk_0;
    /* 004 */ u8 pad_4[0xc];
    /* 010 */ u32 unk_010[4];
    /* 020 */ Texture *texture;  /* "Snow" or "Confetti" */
    /* 024 */ s16 positions[64][3];
    /* 1a4 */ VecFx32 lastEye;
    /* 1b0 */ s32 swayPhase;
    /* 1b4 */ fx32 sway[8];
    /* 1d4 */ fx32 fall;
    /* 1d8 */ u8 isConfetti;
};

typedef s16 fx16;

struct Cols_0203bb9c { u16 c[8]; };

struct Part_0203bb9c { s16 x, y, z; };

struct Obj_0203bb9c {
    u8 pad0[0x20];
    Texture *f20;
    Part_0203bb9c p[64];
    s32 f1a4;
    s32 f1a8;
    s32 f1ac;
    s32 f1b0;
    s32 a1b4[8];
    s32 f1d4;
    u8 b1d8;
};

struct SVec_0203b9e0 {
    s16 x, y, z;
};

struct UnkStruct_0203b9e0 {
    const void *vtbl;           /* 0x000 */
    u8 f4;                      /* 0x004 */
    u8 pad5[3];
    s32 f8;                     /* 0x008 */
    s16 fc;                     /* 0x00c */
    u8 fe;                      /* 0x00e */
    u8 ff;                      /* 0x00f */
    u8 pad10[0x20 - 0x10];
    void *res;                  /* 0x020 */
    SVec_0203b9e0 vec[64];      /* 0x024 */
    s32 f1a4;                   /* 0x1a4 */
    s32 f1a8;                   /* 0x1a8 */
    s32 f1ac;                   /* 0x1ac */
    s32 f1b0;                   /* 0x1b0 */
    u8 pad1b4[0x1d4 - 0x1b4];
    s32 f1d4;                   /* 0x1d4 */
    u8 f1d8;                    /* 0x1d8 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern Cols_0203bb9c kConfettiColours;
extern WeatherParticleParams kWeatherParticleParams;
extern u8 WeatherParticles_vtable[];
extern char data_02107ea0[];
extern char data_02107ea8[];
extern char data_02107eb4[];

UnkStruct_0203b9e0 *WeatherParticles_ctor(UnkStruct_0203b9e0 *p);
WeatherParticles *WeatherParticles_dtor(WeatherParticles *p);
WeatherParticles *WeatherParticles_deletingDtor(WeatherParticles *p);
void WeatherParticles_Draw(Obj_0203bb9c *o, s32 dt);

#ifdef __cplusplus
}
#endif

#endif /* GAME_EFFECTS_WEATHERPARTICLES_H */
