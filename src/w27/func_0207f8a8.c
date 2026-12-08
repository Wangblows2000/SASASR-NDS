#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 v;
    u16 pad[3];
} UnkEntry_020fd8f4;

extern u8 data_021202bc;
extern UnkEntry_020fd8f4 data_020fd8f4[];
extern UnkEntry_020fd8f4 data_020fd8f6[];
extern UnkEntry_020fd8f4 data_020fd8f8[];
extern UnkEntry_020fd8f4 data_020fd8fa[];
void func_0207f900(void);
void func_0207cae0(s32 a);
void func_0207c708(s32 a, s32 b, s32 c);
void func_02089930(s32 a);
void func_0207c9d0(u16 a, u16 b, u16 c, u16 d);
void func_0207f11c(void (*cb)(void));
void func_0207f998(void);

void func_0207f8a8(void) {
    func_0207f900();
    func_0207cae0(0);
    func_0207c708(0x2e, -1, 0);
    func_02089930(4);
    func_0207c9d0(data_020fd8f4[data_021202bc].v, data_020fd8f8[data_021202bc].v,
                  data_020fd8f6[data_021202bc].v, data_020fd8fa[data_021202bc].v);
    func_0207f11c(func_0207f998);
}

#pragma thumb reset
