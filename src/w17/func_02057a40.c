#include <nitro/types.h>

typedef struct {
    u8 pad0[0x80];
    void **f80;
    void **f84;
    u8 pad88[0x54];
    u8 fdc;
} UnkStruct_02057a40;

void func_02056718(void *p);
void func_0205672c(void *p);

static inline void *getA_02057a40(UnkStruct_02057a40 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f80 == NULL) return NULL;
    return o->f80[i];
}
static inline void *getB_02057a40(UnkStruct_02057a40 *o, u32 i) {
    if (i >= o->fdc) return NULL;
    if (o->f84 == NULL) return NULL;
    return o->f84[i];
}
#pragma thumb on
s32 func_02057a40(UnkStruct_02057a40 *o, u32 i) {
    void *p = getA_02057a40(o, i);
    if (p != NULL) {
        func_02056718(p);
    } else {
        return 1;
    }
    p = getB_02057a40(o, i);
    if (p != NULL) {
        func_0205672c(p);
    } else {
        return 1;
    }
    return 0;
}
#pragma thumb reset
