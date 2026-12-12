#ifndef W64_TAB61C_H
#define W64_TAB61C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 12-byte slot table at 0x0212061c, each field is its own symbol */
typedef struct { u8 v; u8 pad[11]; } W64SlotU8;
typedef struct { u16 v; u8 pad[10]; } W64SlotU16;
typedef struct { char *v; u8 pad[8]; } W64SlotPtr;
typedef struct { u32 v; u8 pad[8]; } W64SlotU32;

extern W64SlotU8 data_0212061c[];  /* id */
extern W64SlotU8 data_0212061d[];  /* flag */
extern W64SlotU16 data_0212061e[];
extern W64SlotPtr data_02120620[]; /* name */
extern W64SlotU32 data_02120624[];

#ifdef __cplusplus
}
#endif
#endif
