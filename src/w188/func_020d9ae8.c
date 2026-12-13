#include <nitro/types.h>

typedef struct {
    u8 _0[0x3c];
    u32 tab[1];
} UnkStruct_020d9ae8;

void func_020d92d8(void);
void func_020d92e8(void);
void func_020d7510(void *p, u32 size);

#pragma thumb on
void func_020d9ae8(UnkStruct_020d9ae8 *p, u32 idx, u32 val) {
    func_020d92d8();
    p->tab[idx] = val;
    func_020d7510(&p->tab[idx], 4);
    func_020d92e8();
}
#pragma thumb reset
