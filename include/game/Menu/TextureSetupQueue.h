#ifndef GAME_MENU_TEXTURESETUPQUEUE_H
#define GAME_MENU_TEXTURESETUPQUEUE_H

#include <nitro/types.h>
#include "base.h"

typedef struct TextureSetupQueue TextureSetupQueue;
typedef struct UnkArrA_0204a04c UnkArrA_0204a04c;
typedef struct UnkArrB_0204a04c UnkArrB_0204a04c;
typedef struct UnkArr_0204a024 UnkArr_0204a024;
typedef struct UnkEnt_0204a04c UnkEnt_0204a04c;
typedef struct UnkStruct_0204a024 UnkStruct_0204a024;
typedef struct UnkStruct_0204a04c UnkStruct_0204a04c;

struct TextureSetupQueue {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ s32 textureCount;  /* 00 */
    /* 008 */ s32 textureCapacity;
    /* 00c */ u8 pad_c[0x4];
    /* 010 */ s32 modelCount;  /* 0c */
    /* 014 */ s32 modelCapacity;
    /* 018 */ s32 count;  /* 18 */
};

struct UnkEnt_0204a04c {
    u8 pad[0xa4];
    void *fa4;
    u8 pada8[0x10];
    void *fb8;
    s32 fbc;
    u8 padc0[4];
    void *fc4;
};

struct UnkArrA_0204a04c { s32 n; s32 cap; void **data; };

struct UnkArrB_0204a04c { s32 n; s32 cap; UnkEnt_0204a04c **data; };

struct UnkStruct_0204a04c { UnkArrA_0204a04c a; UnkArrB_0204a04c b; s32 f18; };

struct UnkArr_0204a024 { s32 n; s32 cap; void **data; };

struct UnkStruct_0204a024 { UnkArr_0204a024 a; UnkArr_0204a024 b; s32 f18; };

#ifdef __cplusplus
extern "C" {
#endif

UnkStruct_0204a024 *TextureSetupQueue_ctor(UnkStruct_0204a024 *o);
void TextureSetupQueue_Update(UnkStruct_0204a04c *o);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_TEXTURESETUPQUEUE_H */
