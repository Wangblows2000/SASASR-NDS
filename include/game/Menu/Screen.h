#ifndef GAME_MENU_SCREEN_H
#define GAME_MENU_SCREEN_H

#include <nitro/types.h>
#include "base.h"

typedef struct Screen Screen;

struct Screen {
    /* 000 */ u8 pad_0[0x1];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 Screen_vtable[];

void Screen_ctor(u8 *p0);
void Screen_dtor(void);
s32 Screen_deletingDtor(s32 p0);
void Screen_dtorBase(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCREEN_H */
