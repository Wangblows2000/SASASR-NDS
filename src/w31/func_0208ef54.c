#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0208eeb0 {
    u32 w[4];
    void *unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0 *next;
} UnkStruct_0208eeb0;
void func_020758ec(u32, void *, u32);
extern UnkStruct_0208eeb0 *data_0212040c;

void func_0208ef54(void) {
    UnkStruct_0208eeb0 *p = data_0212040c;
    while (p) {
        UnkStruct_0208eeb0 *cur = p;
        p = p->next;
        if (cur->unk10) {
            func_020758ec(4, cur->unk10, 0);
        }
        func_020758ec(4, cur, 0);
    }
    data_0212040c = 0;
}

#pragma thumb reset
