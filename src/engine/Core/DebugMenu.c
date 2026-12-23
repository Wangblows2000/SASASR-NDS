#include <nitro/types.h>
#include "engine/Core/DebugMenu.h"

#pragma thumb on

void *DebugMenu_ctor(void *self) {
    return self;
}

s32 DebugMenu_IsOpen(void) {
    return 0;
}

s32 DebugMenu_IsPadEnabled(void) {
    return 0;
}

void DebugMenu_unk_0203c900(void) {
}

void DebugMenu_unk_0203c904(void) {
}

s32 DebugMenu_ShouldUpdateGame(void) {
    return 1;
}

void DebugMenu_unk_0203c90c(void) {
}

void DebugMenu_AddInt(void) {
}

void DebugMenu_AddFixed(void) {
}

void func_0203c918(void) {
}

void func_0203c91c(void) {
}

#pragma thumb reset

