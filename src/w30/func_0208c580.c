#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x84];
    u32 f84;
} UnkStruct_0212038c;

typedef struct {
    void *p;
} UnkHandle_0208c580;

extern UnkStruct_0212038c *data_0212038c;
extern void func_0208d650(void *p);
extern void func_0208cb60(u32 v, void *p);

void func_0208c580(UnkHandle_0208c580 h) {
    func_0208d650(&h);
    func_0208cb60(data_0212038c->f84, h.p);
}

#pragma thumb reset
