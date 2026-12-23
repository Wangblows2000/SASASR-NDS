#ifndef ENGINE_TEXTURE_TEXTURE_H
#define ENGINE_TEXTURE_TEXTURE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"

typedef struct NameHash NameHash;
typedef struct Texture Texture;
typedef struct UnkStruct_0203a4f8 UnkStruct_0203a4f8;

struct Texture {
    /* 000 */ void *unk_0;
    /* 004 */ u8 pad_4[0x8];
    /* 00c */ s32 format;  /* GXTexFmt */
    /* 010 */ s32 unk_10;  /* second extra argument of Texture_LoadEx, always -1 */
    /* 014 */ s32 unk_14;  /* always -1 */
    /* 018 */ u32 texAddr;  /* 1 = not in VRAM */
    /* 01c */ u32 plttAddr;
    /* 020 */ NameHash package;
    /* 024 */ NameHash texelName;  /* "<name>_texel" */
    /* 028 */ NameHash indexName;  /* "<name>_index", format 5 only */
    /* 02c */ NameHash paletteName;  /* "<name>_palette" */
    /* 030 */ u8 keepLoaded;  /* main RAM copy is held until the destructor */
    /* 031 */ u8 pad_31[0x3];
    /* 034 */ u32 texKey;  /* NNSGfdTexKey */
    /* 038 */ u32 plttKey;
};

struct UnkStruct_0203a4f8 {
    const void *vtbl;   /* 0x00 */
    u32 key;            /* 0x04 */
    s32 f8;             /* 0x08 */
    s32 fc;             /* 0x0c */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    s32 f18;            /* 0x18 */
    s32 f1c;            /* 0x1c */
    u32 f20;            /* 0x20 */
    NameHash f24;  /* 0x24 */
    NameHash f28;  /* 0x28 */
    NameHash f2c;  /* 0x2c */
    u8 f30;             /* 0x30 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 Texture_vtable[];
extern char data_02107c20[];
extern char data_02107c28[];
extern char data_02107c34[];

UnkStruct_0203a4f8 *Texture_Load(NameHash a, u32 b, u32 c, u32 d, u32 e);
UnkStruct_0203a4f8 *Texture_LoadEx(NameHash hash, const char *name, s32 a2, s32 a3, s32 a4, u8 a5, NameHash key);
Texture *Texture_dtor(Texture *self);
Texture *Texture_deletingDtor(Texture *self);
void Texture_Upload(Texture *p);
void Texture_UploadTo(Texture *p, u32 texKey, u32 plttKey);
void Texture_GetDataSizes(u32 fmt, s32 w, s32 h, s32 *size, s32 *palSize);
void Texture_GetData(Texture *p, void **tex, u32 *texSize, void **idx, u32 *idxSize, void **pltt, u32 *plttSize);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_TEXTURE_TEXTURE_H */
