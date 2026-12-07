#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204c5f0;
typedef struct { const char *f0; } UnkArgs_0204c5f0;
typedef struct { u8 pad[0xc]; UnkArgs_0204c5f0 *fc; } UnkMsg_0204c5f0;
extern void *data_02118470;
u32 func_0203b000(UnkHash_0204c5f0 *h, const char *s);
void func_0204913c(void *, UnkHash_0204c5f0);
void func_0204c5f0(void *o, UnkMsg_0204c5f0 *m) {
    UnkHash_0204c5f0 h;
    h.v = func_0203b000(&h, m->fc->f0);
    func_0204913c(data_02118470, h);
}
#pragma thumb reset
