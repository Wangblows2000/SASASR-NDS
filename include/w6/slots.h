#ifndef W6_SLOTS_H
#define W6_SLOTS_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 4 (id, value) pairs + enable flag (used by RaceResults_AddWinPlayer..RaceResults_AddWin). */
typedef struct UnkSlot_0201f754 {
    u32 id;
    u32 val;
} UnkSlot_0201f754;

typedef struct UnkSlots_0201f754 {
    UnkSlot_0201f754 slot[4];
    u8 enabled;
} UnkSlots_0201f754;

#ifdef __cplusplus
}
#endif
#endif
