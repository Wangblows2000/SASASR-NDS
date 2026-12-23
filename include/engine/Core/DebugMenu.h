#ifndef ENGINE_CORE_DEBUGMENU_H
#define ENGINE_CORE_DEBUGMENU_H

#include <nitro/types.h>
#include "base.h"

typedef struct DebugMenu DebugMenu;

struct DebugMenu {
    /* 000 */ u8 unk_0;
};

#ifdef __cplusplus
extern "C" {
#endif

void *DebugMenu_ctor(void *self);
s32 DebugMenu_IsOpen(void);
s32 DebugMenu_IsPadEnabled(void);
void DebugMenu_unk_0203c900(void);
void DebugMenu_unk_0203c904(void);
s32 DebugMenu_ShouldUpdateGame(void);
void DebugMenu_unk_0203c90c(void);
void DebugMenu_AddInt(void);
void DebugMenu_AddFixed(void);
void func_0203c918(void);
void func_0203c91c(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_CORE_DEBUGMENU_H */
