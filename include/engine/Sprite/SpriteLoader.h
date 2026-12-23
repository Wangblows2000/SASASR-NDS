#ifndef ENGINE_SPRITE_SPRITELOADER_H
#define ENGINE_SPRITE_SPRITELOADER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"

typedef struct BgScreen BgScreen;
typedef struct NameHash NameHash;
typedef struct UnkObj_0203f118 UnkObj_0203f118;
typedef struct UnkObj_0203f1b8 UnkObj_0203f1b8;


#ifdef __cplusplus
extern "C" {
#endif

extern char data_02108004[];
extern char data_0210800c[];
extern char data_02108014[];
extern char data_02108020[];
extern char data_0210802c[];
extern char data_02108038[];

u8 *Sprite_Load(const char *name, NameHash h, s32 a2);
u8 *AnimatedSprite_Load(const char *name, NameHash h, s32 a2);
u8 *BgScreen_Load(const char *name, NameHash h, s32 a2);
void Sprite_Unload(UnkObj_0203f118 *o);
void AnimatedSprite_Unload(UnkObj_0203f1b8 *o);
void BgScreen_Unload(BgScreen *o);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_SPRITELOADER_H */
