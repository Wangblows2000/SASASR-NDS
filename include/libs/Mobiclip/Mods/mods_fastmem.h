#ifndef LIBS_MOBICLIP_MODS_MODS_FASTMEM_H
#define LIBS_MOBICLIP_MODS_MODS_FASTMEM_H

#include <nitro/types.h>
#include "base.h"
#include "libs/Mobiclip/Mods/ModsFileStream.h"

typedef struct ModsFastMem ModsFastMem;
typedef struct UnkStruct_02118bac UnkStruct_02118bac;

struct UnkStruct_02118bac {
    u8 pad0[4];
    void *f4;
    void *f8;
    u32 fc;
    u8 *f10;
    u32 f14;
    u8 *f18;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kModsCoeffTableA[];
extern u8 kModsFrameDecoderCode[];
extern u8 kModsPixelClampTable[];
extern u8 kModsRgb5ClampTable[];
extern ModsFastMem sModsFastMem;

s32 Mods_GetItcmSize(void);
s32 Mods_GetDtcmSize(void);
void Mods_SetItcm(s32 p0, s32 p1);
void Mods_SetDtcm(s32 p0, s32 p1);
void *Mods_GetFrameDecoderCode(void);
void *Mods_GetCoeffTable(void);
void *Mods_GetRgb5ClampTable(void);
void *Mods_GetPixelClampTable(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_MOBICLIP_MODS_MODS_FASTMEM_H */
