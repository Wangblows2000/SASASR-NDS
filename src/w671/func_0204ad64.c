// data: 0x021082f8-0x02108304
#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_0204ad64;

typedef struct {
    s32 f0;
    s32 f4;
    void *f8;
} UnkGlob_0204ad64;

extern void *data_021145cc;
extern char data_02108304[];
extern char data_02108320[];
extern char data_02108334[];
extern char data_02108374[];
extern char data_021083bc[];
extern char data_021083cc[];

UnkGlob_0204ad64 data_021082f8 = {0, 0, data_02108304};

u32 func_0203b000(UnkHash_0204ad64 *h, const char *s);
void func_02005810(void *, UnkHash_0204ad64, void *);
BOOL func_0203b084(void);
void func_0203b088(const char *, void *, s32 *, s32);
s32 func_02005b18(void *, UnkHash_0204ad64, UnkHash_0204ad64);
void func_0203aef8(void *);
void func_0203af64(void *);

typedef struct {
    s32 f0;
} UnkRef_0204ad64;

static inline void w671_ref_assign(UnkRef_0204ad64 *r, const UnkRef_0204ad64 *v) {
    s32 x = v->f0;
    func_0203aef8(r);
    r->f0 = x;
    func_0203af64(r);
}

static inline void w671_ref_set(UnkRef_0204ad64 *r, s32 v) {
    UnkRef_0204ad64 t;
    t.f0 = v;
    w671_ref_assign(r, &t);
}

static inline UnkHash_0204ad64 w671_mk(const char *s) {
    UnkHash_0204ad64 h;
    h.v = func_0203b000(&h, s);
    return h;
}

#pragma thumb on
void func_0204ad64(UnkRef_0204ad64 *o) {
    s32 z;
    func_02005810(data_021145cc, w671_mk(data_02108320), data_021082f8.f8);
    z = 0;
    data_021082f8.f4 = 0;
    if (func_0203b084()) {
        func_0203b088(data_02108334, &data_021082f8.f4, &z, 0);
        func_0203b088(data_02108374, &data_021082f8, &z, 0);
    } else {
        data_021082f8.f4 = func_02005b18(data_021145cc, w671_mk(data_02108320), w671_mk(data_021083bc));
        data_021082f8.f0 = func_02005b18(data_021145cc, w671_mk(data_02108320), w671_mk(data_021083cc));
    }
    w671_ref_set(o, data_021082f8.f4);
    w671_ref_set((UnkRef_0204ad64 *)((u8 *)o + 0x1c), data_021082f8.f0);
}
#pragma thumb reset
