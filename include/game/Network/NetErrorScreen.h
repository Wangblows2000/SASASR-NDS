#ifndef GAME_NETWORK_NETERRORSCREEN_H
#define GAME_NETWORK_NETERRORSCREEN_H

#include <nitro/types.h>
#include "base.h"

typedef struct NetErrorPicture NetErrorPicture;
typedef struct UnkEnt_02041254 UnkEnt_02041254;
typedef struct UnkStruct_0204104c UnkStruct_0204104c;

struct NetErrorPicture {
    /* 000 */ const void *palette;  /* LZ, to 0x05000400 */
    /* 004 */ const void *characters;  /* LZ, sub BG0 characters */
    /* 008 */ const void *screen;  /* LZ, sub BG0 screen */
};

struct UnkEnt_02041254 {
    u8 data[0xc];
};

struct UnkStruct_0204104c {
    void *f0;
    void *f4;
    void *f8;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sNetErrorScreenNotShown;
extern u8 sNetErrorScreenEnabled[];
extern UnkEnt_02041254 kNetErrorScreens[][8];
extern u32 sNetErrorStackGuard;
extern u8 *const sNetErrorStack;
extern u8 sNetErrorThread[];

void NetErrorScreen_VBlankIntr(void);
void NetErrorScreen_ThreadMain(UnkStruct_0204104c *arg);
void NetErrorScreen_Show(s32 idx);
void NetErrorScreen_SetEnabled(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_NETWORK_NETERRORSCREEN_H */
