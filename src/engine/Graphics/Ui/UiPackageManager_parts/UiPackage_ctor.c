#include <nitro/types.h>
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiObjectDefList.h"
#include "engine/Text/UiStringTable.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

s32 UiPackage_ctor(u8 *p0) {
    *(u8 *)p0 = 0;
    *(u8 *)((u8 *)p0 + 0x1) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x14) = 0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    *(u32 *)((u8 *)p0 + 0x1c) = 0;
    *(u32 *)((u8 *)p0 + 0x20) = 0;
    *(u32 *)((u8 *)p0 + 0x24) = 0;
    *(u32 *)((u8 *)p0 + 0x28) = 0;
    *(u32 *)((u8 *)p0 + 0x2c) = 0;
    *(u32 *)((u8 *)p0 + 0x30) = 0;
    *(u32 *)((u8 *)p0 + 0x34) = 0;
    *(u32 *)((u8 *)p0 + 0x38) = 0;
    *(u32 *)((u8 *)p0 + 0x3c) = 0;
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    *(u32 *)((u8 *)p0 + 0x44) = 0;
    *(u32 *)((u8 *)p0 + 0x48) = 0;
    UiStringTable_ctor(((u8 *)p0 + 0x2a4));
    UiKeyframeBank_ctor(((u8 *)p0 + 0x2ac));
    UiObjectDefList_ctor(((u8 *)p0 + 0x2b4));
    return (s32)p0;
}

#pragma thumb reset
