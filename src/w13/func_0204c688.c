#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c688;
typedef struct { const char *f0; s32 f4; } UnkArgs_0204c688;
typedef struct { u8 pad[0xc]; UnkArgs_0204c688 *fc; } UnkMsg_0204c688;
extern void *data_02118470;
u32 func_0203b000(UnkHash_0204c688 *h, const char *s);
void func_020492c0(void *, UnkHash_0204c688, s32, s32);
void func_0204c688(void *o, UnkMsg_0204c688 *m) {
    UnkHash_0204c688 h;
    h.v = func_0203b000(&h, m->fc->f0);
    func_020492c0(data_02118470, h, m->fc->f4, 0);
}
#pragma thumb reset
