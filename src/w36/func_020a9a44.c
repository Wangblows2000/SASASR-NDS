#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNode_020a9a44 {
    u8 pad0[0xc];
    struct UnkNode_020a9a44 *next;
} UnkNode_020a9a44;

typedef struct {
    u8 pad0[0x40];
    UnkNode_020a9a44 *head;
    UnkNode_020a9a44 *first;
    UnkNode_020a9a44 *last;
} UnkList_020a9a44;

extern char data_02110fe0[];
extern char data_02110ffc[];
extern char data_02111028[];

void func_0209c578(int a, int b, int c, const char *fmt, ...);
void func_0209c69c(void *p);

void func_020a9a44(UnkList_020a9a44 *l, UnkNode_020a9a44 *n) {
    UnkNode_020a9a44 *p;
    UnkNode_020a9a44 *q;
    if (l == 0 || n == 0) {
        func_0209c578(1, 4, 2, data_02110fe0);
        return;
    }
    if (l->head == 0) {
        func_0209c578(1, 4, 2, data_02110fe0);
        return;
    }
    p = l->first;
    if (p == l->last && p == n) {
        q = n->next;
        l->last = q;
        l->first = q;
        l->head = q;
    } else if (p == n) {
        q = p->next;
        l->first = q;
        l->head = q;
    } else {
        for (q = p->next; q != n; q = q->next) {
            if (q == 0) {
                func_0209c578(1, 4, 1, data_02110ffc);
                return;
            }
            p = q;
        }
        p->next = n->next;
    }
    func_0209c578(1, 4, 8, data_02111028);
    func_0209c69c(n);
}

#pragma thumb reset
