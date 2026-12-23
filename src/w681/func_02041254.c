#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0;
    u8 pad1[0x53];
} UnkInfo_02041254;

extern u8 data_02108070;
extern u8 data_0210806c;
typedef struct {
    u8 data[0xc];
} UnkEnt_02041254;

extern UnkEnt_02041254 data_02108074[][8];
/* declared const so its load may pass the stack-argument stores; probably a function-local
 * `static u8 *const stack = func_02038338(0x1000);` with this word as its guard */
extern u32 data_02117768;
extern u8 *const data_0211776c;
extern u8 data_02117770[];

void func_020d8578(UnkInfo_02041254 *);
u8 *func_02038338(u32);
void func_0204104c(void *);
void func_020d6b04(void *, void (*)(void *), void *, void *, u32, u32);
void func_020d6da8(void *);
void func_020d6ddc(void);

void func_02041254(s32 idx) {
    UnkInfo_02041254 info;
    UnkEnt_02041254 *ent;
    if (data_02108070 != 0 && data_0210806c != 0) {
        data_0210806c = 0;
        func_020d8578(&info);
        ent = &data_02108074[idx][info.f0];
        if (!(data_02117768 & 1)) {
            *(u8 **)&data_0211776c = func_02038338(0x1000);
            data_02117768 |= 1;
        }
        func_020d6b04(data_02117770, func_0204104c, ent, data_0211776c + 0x1000, 0x1000, 0);
        func_020d6da8(data_02117770);
        func_020d6ddc();
    }
}

#pragma thumb reset
