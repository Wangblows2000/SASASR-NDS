#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204b54c;
typedef struct {
    void *f0;
    UnkHash_0204b54c f4;
    u8 pad8[8];
    UnkHash_0204b54c f10;
    u32 f14;
    UnkHash_0204b54c f18;
} UnkStruct_0204b54c;
extern UnkStruct_0204b54c data_02118480;
extern void *data_021145cc;
extern UnkHash_0204b54c data_02118484;
extern UnkHash_0204b54c data_02118490;
extern UnkHash_0204b54c data_02118498;
u32 func_0203b000(UnkHash_0204b54c *h, const char *s);
BOOL func_02005ed0(void *, UnkHash_0204b54c);
void func_02005810(void *, UnkHash_0204b54c, const char *);
void *func_02005b18(void *, UnkHash_0204b54c, UnkHash_0204b54c);
BOOL func_02053f44(UnkHash_0204b54c *, void *);
BOOL func_0204b54c(const char *a, const char *b) {
    void *r;
    UnkHash_0204b54c h1;
    UnkHash_0204b54c h2;
    h1.v = func_0203b000(&h1, a);
    data_02118480.f4 = h1;
    h2.v = func_0203b000(&h2, b);
    data_02118480.f10 = h2;
    if (!func_02005ed0(data_021145cc, data_02118484)) {
        func_02005810(data_021145cc, data_02118484, a);
    }
    r = func_02005b18(data_021145cc, data_02118484, data_02118490);
    if (r == NULL) {
        return FALSE;
    }
    data_02118480.f0 = r;
    return func_02053f44(&data_02118498, r);
}
#pragma thumb reset
