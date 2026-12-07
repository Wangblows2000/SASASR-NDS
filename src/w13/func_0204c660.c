#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c660;
typedef struct { const char *f0; s32 f4; } UnkArgs_0204c660;
typedef struct { u8 pad[0xc]; UnkArgs_0204c660 *fc; } UnkMsg_0204c660;
extern void *data_02118470;
u32 func_0203b000(UnkHash_0204c660 *h, const char *s);
void func_02049280(void *, UnkHash_0204c660, s32);
void func_0204c660(void *o, UnkMsg_0204c660 *m) {
    UnkHash_0204c660 h;
    h.v = func_0203b000(&h, m->fc->f0);
    func_02049280(data_02118470, h, m->fc->f4);
}
#pragma thumb reset
