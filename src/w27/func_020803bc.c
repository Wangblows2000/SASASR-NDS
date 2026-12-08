#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 attr01;
    u16 attr2;
} UnkOam_020803bc;

typedef struct {
    u16 v;
    u16 pad[3];
} UnkEntry_020fd93c;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[6];
    UnkOam_020803bc *oam;
} UnkStruct_021202c8;

extern UnkStruct_021202c8 data_021202c8;
extern UnkEntry_020fd93c data_020fd93c[];
extern UnkEntry_020fd93c data_020fd93e[];
extern UnkEntry_020fd93c data_020fd940[];
extern UnkEntry_020fd93c data_020fd942[];
void func_0208044c(void);
void func_0207cae0(s32 a);
void func_02089930(s32 a);
void func_0207c708(s32 a, s32 b, s32 c);
UnkOam_020803bc *func_0208cac0(s32 a, s32 b);
void func_0207c9d0(u16 a, u16 b, u16 c, u16 d);
void func_0207f11c(void (*cb)(void));
void func_02080550(void);

void func_020803bc(void) {
    s32 prio = 3;
    data_021202c8.f1 = 0;
    func_0208044c();
    func_0207cae0(0x10);
    func_02089930(prio);
    func_0207c708(0x39, -1, 0);
    data_021202c8.oam = func_0208cac0(0, 0x5b);
    data_021202c8.oam->attr01 = (data_021202c8.oam->attr01 & 0xfe00ff00) | 0x00e00084;
    data_021202c8.oam->attr2 = (data_021202c8.oam->attr2 & ~0xc00) | (prio << 10);
    func_0207c9d0(data_020fd93c[data_021202c8.f0].v, data_020fd940[data_021202c8.f0].v,
                  data_020fd93e[data_021202c8.f0].v, data_020fd942[data_021202c8.f0].v);
    func_0207f11c(func_02080550);
}

#pragma thumb reset
