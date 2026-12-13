#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_020369c8;
typedef struct { u8 pad0[4]; u8 f4; } UnkSub_020369c8;
typedef struct {
    u8 pad0[0x40];
    UnkSub_020369c8 *f40;
} UnkObj_020369c8;
typedef struct {
    u8 pad0[0x938];
    s32 f938;
} UnkStruct_020369c8;

extern u32 data_02114cf0;
extern UnkHash_020369c8 data_02114cf4;
extern char data_021047c8[];
extern void *data_027e0060;
u32 func_0203b000(UnkHash_020369c8 *, const char *);
UnkObj_020369c8 *func_0200f718(void *, u32);
UnkObj_020369c8 *func_0200f778(void *, UnkObj_020369c8 *);

#pragma thumb on
static inline UnkHash_020369c8 getHash_020369c8(void) {
    if (!(data_02114cf0 & 1)) {
        data_02114cf4.v = func_0203b000(&data_02114cf4, data_021047c8);
        data_02114cf0 |= 1;
    }
    return data_02114cf4;
}

BOOL func_020369c8(UnkStruct_020369c8 *o) {
    UnkObj_020369c8 *r;
    r = func_0200f718(data_027e0060, getHash_020369c8().v);
    if (r != NULL) {
        while (r != NULL) {
            if (r->f40->f4 == 0) {
                r->f40->f4 = 1;
            }
            r = func_0200f778(data_027e0060, r);
        }
    }
    if (o->f938 == 0) return TRUE;
    return FALSE;
}
#pragma thumb reset
