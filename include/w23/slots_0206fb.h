#ifndef W23_SLOTS_0206FB_H
#define W23_SLOTS_0206FB_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} W23Nibbles;

/* 0x24-byte entries at blk10 + 0x300 (9 entries). */
typedef struct {
    u8 unk0;
    u8 type;      /* 0x01 */
    u8 unk2;
    u8 len;       /* 0x03 */
    u8 data[0x20]; /* 0x04 */
} W23Slot;

#ifdef __cplusplus
}
#endif

#endif
