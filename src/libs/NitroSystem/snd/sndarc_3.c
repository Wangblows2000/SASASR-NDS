#include <nitro/types.h>
#include "libs/NitroSystem/snd/sndarc.h"
#include "engine/Resource/File.h"

typedef struct UnkStruct_020c77f0 UnkStruct_020c77f0;

struct UnkStruct_020c77f0 { u8 pad[0x7c]; SpeechQueueEntry v; };

#pragma thumb on
void SndArc_GetFileID(SpeechQueueEntry *out) {
    *out = (*(UnkStruct_020c77f0 * *)&sCurrent)->v;
}

s32 NNS_SndArcGetFileAddress(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x90);
    if ((u32)(s32)p0 >= (u32)*(u32 *)((u8 *)*(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x90) + 0x8)) {
        return 0;
    }
    return *(u32 *)((u8 *)(t0 + ((s32)p0 << 4)) + 0x14);
}

void NNS_SndArcSetFileAddress(s32 p0, s32 p1) {
    *(u32 *)((u8 *)(*(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x90) + ((s32)p0 << 4)) + 0x14) = p1;
}

s32 SndArc_GetFilePath(void) {
    return *(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x84);
}

s32 SndArc_GetSeekCacheBuffer(void) {
    return *(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x88);
}

s32 SndArc_GetSeekCacheSize(void) {
    return *(u32 *)(*(u32 *)((u8 *)&sCurrent) + 0x8c);
}

void InfoDisposeCallback(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p2 + 0x98) = 0;
}

void FatDisposeCallback(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p2 + 0x90) = 0;
}

void SymbolDisposeCallback(s32 p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p2 + 0x94) = 0;
}

#pragma thumb reset

