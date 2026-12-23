#ifndef W15_G_H
#define W15_G_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* parts of the global state at *gGameData used by the 0205xxxx option menus */
typedef struct UnkGElem_w15 {
    u8 name[10];
    u8 pad[14];
} UnkGElem_w15;

typedef struct UnkG_w15 {
    u8 pad0[0x10];
    UnkGElem_w15 arr[(0x1484 - 0x10) / 0x18];
    u8 pad1[0x1484 - 0x10 - ((0x1484 - 0x10) / 0x18) * 0x18];
    u8 sel;  /* 0x1484 */
} UnkG_w15;

extern UnkG_w15 *gGameData;

#ifdef __cplusplus
}
#endif
#endif
