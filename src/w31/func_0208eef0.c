#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_0208eeb0 {
    u32 w[4];
    u32 unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0 *next;
} UnkStruct_0208eeb0;
void func_020758ec(u32, void *, u32);
extern UnkStruct_0208eeb0 *data_0212040c;

void func_0208eef0(UnkStruct_0208eeb0 *node) {
    UnkStruct_0208eeb0 *p = data_0212040c;
    if (p == 0) {
        return;
    }
    if (p == node) {
        UnkStruct_0208eeb0 *next = p->next;
        func_020758ec(4, p, 0);
        data_0212040c = next;
        return;
    }
    while (p->next) {
        if (p->next != node) {
            p = p->next;
        } else {
            UnkStruct_0208eeb0 *q = *(UnkStruct_0208eeb0 *volatile *)&p->next;
            p->next = q->next;
            func_020758ec(4, q, 0);
            return;
        }
    }
}

#pragma thumb reset
