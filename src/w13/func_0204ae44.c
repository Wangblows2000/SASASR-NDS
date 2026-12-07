#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 v; } UnkHash_0204ae44;
typedef struct { void *f0; void *f4; } UnkStruct_0204ae44;
extern UnkStruct_0204ae44 data_021082f8;
extern char data_021083bc[];
extern char data_02108320[];
extern char data_021083cc[];
extern void *data_021145cc;
BOOL func_0203b084(void);
void func_02038350(void *);
u32 func_0203b000(UnkHash_0204ae44 *h, const char *s);
void func_02005c60(void *, UnkHash_0204ae44, UnkHash_0204ae44);
void func_02005aac(void *, UnkHash_0204ae44);
static inline UnkHash_0204ae44 MakeHash_0204ae44(const char *s) {
    UnkHash_0204ae44 h;
    h.v = func_0203b000(&h, s);
    return h;
}
void func_0204ae44(void) {
    if (func_0203b084()) {
        func_02038350(data_021082f8.f4);
        func_02038350(data_021082f8.f0);
    } else {
        func_02005c60(data_021145cc, MakeHash_0204ae44(data_02108320), MakeHash_0204ae44(data_021083bc));
        func_02005c60(data_021145cc, MakeHash_0204ae44(data_02108320), MakeHash_0204ae44(data_021083cc));
    }
    func_02005aac(data_021145cc, MakeHash_0204ae44(data_02108320));
}
#pragma thumb reset
