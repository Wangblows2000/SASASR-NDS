#include <nitro/types.h>
#include "engine/Graphics/Ui/UiPackageManager.h"
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiObject.h"
#include "engine/Graphics/Ui/UiObjectDefList.h"
#include "engine/Graphics/Ui/UiSceneManager.h"
#include "engine/Text/UiFont.h"
#include "engine/Text/UiStringTable.h"

#pragma thumb on

void UiFontHandler_Register(void) {
    ((s32 (*)())UiFontList_AddBlock)(gUiFonts);
}

void UiFontHandler_Unregister(void) {
    ((s32 (*)())UiFontList_RemoveBlock)(gUiFonts);
}

void UiFontHandler_dtor(void) {
}

s32 _ZdlPv();

s32 UiFontHandler_deletingDtor(s32 p0) {
    _ZdlPv();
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
    _ZdlPv();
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
    _ZdlPv();
    return (s32)p0;
}

void UiSceneHandler_Register(void) {
    ((s32 (*)())UiSceneManager_AddScenes)(((u8 *)&gUiSceneManager));
}

void UiSceneHandler_Unregister(void) {
    ((s32 (*)())UiSceneManager_RemoveScenes)(((u8 *)&gUiSceneManager));
}

void UiSceneHandler_dtor(void) {
}

s32 UiSceneHandler_deletingDtor(s32 p0) {
    _ZdlPv();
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
    _ZdlPv();
    return (s32)p0;
}

#pragma thumb reset

