#ifndef ENGINE_TEXTURE_TEXTUREPACK_H
#define ENGINE_TEXTURE_TEXTUREPACK_H

#include <nitro/types.h>
#include "base.h"

typedef struct TexturePack TexturePack;
typedef struct TexturePackEntry TexturePackEntry;

struct TexturePackEntry {
    /* 000 */ char name [16];
    /* 010 */ u32 size;  /* bytes of data */
    /* 014 */ u32 info;  /* texture: image parameter, the upload fills in the low half (address >> 3); palette: address after the upload */
    /* 018 */ u8 data[1];
};

struct TexturePack {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 numTextures;
    /* 008 */ s32 numPalettes;
    /* 00c */ u32 texKey;
    /* 010 */ u32 plttKey;
    /* 014 */ TexturePackEntry entries[1];  /* textures first, then palettes */
};

#ifdef __cplusplus
extern "C" {
#endif

BOOL TexturePack_NameEquals(const s8 *name, const s8 *str);
s32 TexturePack_FindPalette(TexturePack *dict, const s8 *str);
s32 TexturePack_FindTexture(TexturePack *dict, const s8 *str);
void TexturePack_Upload(TexturePack *p, u32 texKey, u32 plttKey);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_TEXTURE_TEXTUREPACK_H */
