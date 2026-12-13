#include <nitro/types.h>

typedef struct {
    u8 unk0[0x14];
} UnkStruct_02073dec;

void func_02073dec(UnkStruct_02073dec *p);
void func_02071c70(void *a, UnkStruct_02073dec *p);

#pragma thumb on
void func_02071c54(void *a) {
    UnkStruct_02073dec s;
    func_02073dec(&s);
    func_02071c70(a, &s);
}
#pragma thumb reset
