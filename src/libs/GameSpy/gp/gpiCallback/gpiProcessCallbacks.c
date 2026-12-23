#include <nitro/types.h>

#pragma thumb on

typedef struct Node_020a5fdc {
    u32 a;
    u32 b;
    void *ctx;
    s32 type;
    u32 id;
    struct Node_020a5fdc *next;
} Node_020a5fdc;

void gpiCallCallback(void *p, Node_020a5fdc *n);

#define HEAD(o) (((Node_020a5fdc **)((o) + 0x5d8))[0])
#define TAIL(o) (((Node_020a5fdc **)((o) + 0x5d8))[1])

int gpiProcessCallbacks(u8 **p, u32 id) {
    u8 *o = *p;
    Node_020a5fdc *n;
    Node_020a5fdc *next;
    if (id != 0) {
        Node_020a5fdc *prev = 0;
        Node_020a5fdc *head = HEAD(o);
        Node_020a5fdc *tail = TAIL(o);
        HEAD(o) = 0;
        TAIL(o) = 0;
        for (n = head; n != 0; n = next) {
            next = n->next;
            if (n->id == id || n->type == 1) {
                if (prev != 0)
                    prev->next = next;
                else
                    head = next;
                if (tail == n)
                    tail = prev;
                gpiCallCallback(p, n);
            } else {
                prev = n;
            }
        }
        if (HEAD(o) != 0) {
            TAIL(o)->next = head;
            TAIL(o) = tail;
        } else {
            HEAD(o) = head;
            TAIL(o) = tail;
        }
        return 0;
    }
    while ((n = HEAD(o)) != 0) {
        HEAD(o) = 0;
        TAIL(o) = 0;
        while (n != 0) {
            next = n->next;
            gpiCallCallback(p, n);
            n = next;
        }
    }
    return 0;
}

#pragma thumb reset
