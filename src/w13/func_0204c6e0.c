#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c6e0;
typedef struct { const char *f0; } UnkArgs_0204c6e0;
typedef struct { u8 pad[0xc]; UnkArgs_0204c6e0 *fc; } UnkMsg_0204c6e0;
extern void *data_02118470;
u32 func_0203b000(UnkHash_0204c6e0 *h, const char *s);
void func_02049308(void *, UnkHash_0204c6e0);
void func_0204c6e0(void *o, UnkMsg_0204c6e0 *m) {
    UnkHash_0204c6e0 h;
    h.v = func_0203b000(&h, m->fc->f0);
    func_02049308(data_02118470, h);
}
#pragma thumb reset
