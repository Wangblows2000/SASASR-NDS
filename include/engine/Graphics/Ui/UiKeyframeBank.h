#ifndef ENGINE_GRAPHICS_UI_UIKEYFRAMEBANK_H
#define ENGINE_GRAPHICS_UI_UIKEYFRAMEBANK_H

#include <nitro/types.h>
#include "base.h"

typedef struct UiKeyframeBank UiKeyframeBank;
typedef struct UiKeyframeTrack UiKeyframeTrack;

struct UiKeyframeBank {
    /* 000 */ s32 count;
    /* 004 */ UiKeyframeTrack *tracks;  /* sorted by key; the word behind the count of the KFRM block */
};

#ifdef __cplusplus
extern "C" {
#endif

void UiKeyframeBank_ctor(u8 *p0);
void UiKeyframeBank_dtor(u8 *p0);
void UiKeyframeBank_SetBlock(u8 *p0, u8 *p1);
void UiKeyframeBank_RemoveBlock(void);
UiKeyframeTrack *UiKeyframeBank_FindTrack(UiKeyframeBank *a, u32 key);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIKEYFRAMEBANK_H */
