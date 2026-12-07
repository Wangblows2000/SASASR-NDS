#ifndef W12_WL_H
#define W12_WL_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 pad0[0xd8];
    u32 unkd8;
} UnkStruct_wlsub;

typedef struct {
    u8 pad0[4];
    UnkStruct_wlsub *h;
    u8 pad8[4];
    u32 unkc;
    u32 state;
} UnkStruct_wl;

u32 func_02041f9c(UnkStruct_wlsub *);
u32 func_02041f94(UnkStruct_wlsub *);
BOOL func_02044088(UnkStruct_wl *);
void func_02044104(UnkStruct_wl *);
void func_02045098(UnkStruct_wl *, u32);
u32 func_02091814(void);
u32 func_02091898(void);
u32 func_02092564(void);

#ifdef __cplusplus
}
#endif
#endif
