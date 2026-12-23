#include <nitro/types.h>
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectDefList.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Text/UiFont.h"
#include "engine/Text/UiStringTable.h"

#pragma thumb on

void UiFontHandler_Register(s32 p0, s32 p1) {
    UiFontList_AddBlock((u8 *)gUiFonts, (u8 *)p1);
}

void UiFontHandler_Unregister(s32 p0, s32 p1) {
    UiFontList_RemoveBlock((u8 *)gUiFonts, (u8 *)p1);
}

void UiFontHandler_dtor(void) {
}

s32 _ZdlPv();

s32 UiFontHandler_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void UiKeyframeHandler_Register(s32 p0, s32 p1) {
    ((s32 (*)())UiKeyframeBank_SetBlock)((*(u32 *)((u8 *)&gUiCurrentPackage) + 0x2ac), p1, *(u32 *)((u8 *)&gUiCurrentPackage));
}

void UiKeyframeHandler_Unregister(s32 p0, s32 p1) {
    ((s32 (*)())UiKeyframeBank_RemoveBlock)((*(u32 *)((u8 *)&gUiCurrentPackage) + 0x2ac), p1, *(u32 *)((u8 *)&gUiCurrentPackage));
}

void UiKeyframeHandler_dtor(void) {
}

s32 UiKeyframeHandler_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void UiObjectDefHandler_Register(s32 p0, s32 p1) {
    ((s32 (*)())UiObjectDefList_AddBlock)((*(u32 *)((u8 *)&gUiCurrentPackage) + 0x2b4), p1, *(u32 *)((u8 *)&gUiCurrentPackage));
}

void UiObjectDefHandler_Unregister(s32 p0, s32 p1) {
    ((s32 (*)())UiObjectDefList_RemoveBlock)((*(u32 *)((u8 *)&gUiCurrentPackage) + 0x2b4), p1, *(u32 *)((u8 *)&gUiCurrentPackage));
}

void UiObjectDefHandler_dtor(void) {
}

s32 UiObjectDefHandler_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void UiSceneHandler_Register(s32 p0, s32 p1) {
    UiSceneManager_AddScenes((UnkTree_02064878 *)((u8 *)&gUiSceneManager), (u32 *)p1);
}

void UiSceneHandler_Unregister(s32 p0, s32 p1) {
    UiSceneManager_RemoveScenes((UiSceneManager *)((u8 *)&gUiSceneManager), (UnkEnt_020648f8 *)p1);
}

void UiSceneHandler_dtor(void) {
}

s32 UiSceneHandler_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void UiStringHandler_Register(s32 p0, s32 p1) {
    ((s32 (*)())UiStringTable_AddBlock)((*(u32 *)((u8 *)&gUiCurrentPackage) + 0x2a4), p1, *(u32 *)((u8 *)&gUiCurrentPackage));
}

void UiStringHandler_Unregister(s32 p0, s32 p1) {
    ((s32 (*)())UiStringTable_RemoveBlock)((*(u32 *)((u8 *)&gUiCurrentPackage) + 0x2a4), p1, *(u32 *)((u8 *)&gUiCurrentPackage));
}

void UiStringHandler_dtor(void) {
}

s32 UiStringHandler_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset

