/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 NNS_SndArcGetFileAddress();
void ArcStrm_OpenFile();
void ArcStrm_CloseFile();
void ArcStrm_ReadFile();
void ArcStrm_CancelFile();
void ArcStrm_OpenMemory();
void ArcStrm_CloseMemory();
void ArcStrm_ReadMemory();
void ArcStrm_CancelMemory();

void ArcStrm_SetSourceFuncs(s32 p0, s32 p1) {
    s32 t0 = NNS_SndArcGetFileAddress(p1);
    if (t0 == 0) {
        *(u32 *)((u8 *)p0 + 0x16c) = (u32)ArcStrm_OpenFile;
        *(u32 *)((u8 *)p0 + 0x170) = (u32)ArcStrm_CloseFile;
        *(u32 *)((u8 *)p0 + 0x174) = (u32)ArcStrm_ReadFile;
        *(u32 *)((u8 *)p0 + 0x178) = (u32)ArcStrm_CancelFile;
        return;
    }
    *(u32 *)((u8 *)p0 + 0x16c) = (u32)ArcStrm_OpenMemory;
    *(u32 *)((u8 *)p0 + 0x170) = (u32)ArcStrm_CloseMemory;
    *(u32 *)((u8 *)p0 + 0x174) = (u32)ArcStrm_ReadMemory;
    *(u32 *)((u8 *)p0 + 0x178) = (u32)ArcStrm_CancelMemory;
}

#pragma thumb reset
