#ifndef W32_TAB61C_H
#define W32_TAB61C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W32Slot {
    u8 unk0;
    u8 pad1[3];
    u32 unk4;
    u32 unk8;
} W32Slot;

extern W32Slot sGameMatchKeys_dwc_match[0x9a];

#ifdef __cplusplus
}
#endif
#endif
