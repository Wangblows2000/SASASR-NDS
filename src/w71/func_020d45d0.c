#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMsg_020d45d0 {
    struct UnkMsg_020d45d0 *next;                 /* 0x0 */
    u32 flags;                                    /* 0x4 */
    void (*exec)(struct UnkMsg_020d45d0 *m);      /* 0x8 */
    void (*done)(struct UnkMsg_020d45d0 *m);      /* 0xc */
} UnkMsg_020d45d0;

typedef struct UnkWorker_020d45d0 {
    u8 thread[0xc0];
    UnkMsg_020d45d0 *volatile head;   /* 0xc0 */
    UnkMsg_020d45d0 end;              /* 0xc4 */
} UnkWorker_020d45d0;

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6e5c(UnkWorker_020d45d0 *t, u32 prio);
void func_020d6d2c(void *q);
u32 func_020d6ec4(UnkWorker_020d45d0 *t);
void func_020d6bcc(void);

#define MAX(a, b) ((a) < (b) ? (b) : (a))

void func_020d45d0(UnkWorker_020d45d0 *t) {
    for (;;) {
        u32 en = func_020d83fc();
        UnkMsg_020d45d0 *m;
        void (*done)(UnkMsg_020d45d0 *);
        u32 cur;
        u32 prio;

        while (t->head == NULL) {
            func_020d6e5c(t, 0);
            func_020d6d2c(NULL);
        }
        m = t->head;
        t->head = t->head->next;
        func_020d6e5c(t, m->flags >> 1);
        func_020d8410(en);
        if (m->exec) {
            m->exec(m);
        }
        en = func_020d83fc();
        done = m->done;
        cur = func_020d6ec4(t);
        prio = (t->head == NULL) ? 0 : MAX(cur, t->head->flags >> 1);
        if (prio != cur) {
            func_020d6e5c(t, prio);
        }
        m->next = NULL;
        m->flags &= ~1;
        if (done) {
            done(m);
        }
        if (m == &t->end) {
            break;
        }
        func_020d8410(en);
    }
    func_020d6bcc();
}

#pragma thumb reset
