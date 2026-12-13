#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMsg_020d4724 {
    struct UnkMsg_020d4724 *next;                 /* 0x0 */
    u32 busy : 1;                                 /* 0x4 */
    u32 prio : 31;
    void (*exec)(struct UnkMsg_020d4724 *m);      /* 0x8 */
    void (*done)(struct UnkMsg_020d4724 *m);      /* 0xc */
} UnkMsg_020d4724;

typedef struct UnkWorker_020d4724 {
    u8 thread[0xc0];
    UnkMsg_020d4724 *volatile head;   /* 0xc0 */
    UnkMsg_020d4724 end;              /* 0xc4 */
} UnkWorker_020d4724;

extern UnkWorker_020d4724 *data_02129664;

BOOL func_020d46f4(void);
u32 func_020d6ec4(UnkWorker_020d4724 *t);
u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020d6da8(UnkWorker_020d4724 *t);

void func_020d4724(UnkMsg_020d4724 *m, void (*exec)(UnkMsg_020d4724 *), void (*done)(UnkMsg_020d4724 *), u32 prio) {
    UnkWorker_020d4724 *t = data_02129664;
    u32 en;

    if (!func_020d46f4() || m->busy) {
        return;
    }
    if (prio > 0x1f) {
        u32 cur = func_020d6ec4(t);
        if (prio == 0x20) {
            prio = cur - 1;
            if (cur == 0) {
                prio = 0;
            }
        } else if (prio == 0x21) {
            prio = cur + 1;
            if (cur >= 0x1f) {
                prio = 0x1f;
            }
        } else if (prio == 0x22) {
            prio = cur;
        } else {
            prio = 0x1f;
        }
    }
    en = func_020d83fc();
    m->busy = 1;
    m->prio = prio;
    m->exec = exec;
    m->done = done;
    if (t->head == NULL) {
        if (m == &t->end) {
            data_02129664 = NULL;
        }
        t->head = m;
        func_020d6da8(t);
    } else {
        UnkMsg_020d4724 *q = t->head;
        if (m == &t->end) {
            while (q->next) {
                q = q->next;
            }
            q->next = m;
            data_02129664 = NULL;
        } else if (q->prio > prio) {
            t->head = m;
            m->next = q;
        } else {
            UnkMsg_020d4724 *next;
            while ((next = q->next) != NULL && next->prio <= prio) {
                q = next;
            }
            m->next = next;
            q->next = m;
        }
    }
    func_020d8410(en);
}

#pragma thumb reset
