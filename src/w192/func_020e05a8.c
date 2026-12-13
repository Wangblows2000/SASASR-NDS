#include <nitro/types.h>

typedef struct UnkTask_020e05a8 UnkTask_020e05a8;
struct UnkTask_020e05a8 {
    s32 (*func)(UnkTask_020e05a8 *t);
    void (*callback)(UnkTask_020e05a8 *t);
    s32 result;
    u32 pad[6];
};

typedef struct {
    u8 pad[0xc0];
    UnkTask_020e05a8 * volatile cur;
} UnkStruct_020e05a8;

void func_020d5174(void *dst, s32 v, u32 n);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020d6d2c(void *q);
void func_020d6bcc(void);
extern u8 data_0212c4ec[];
extern u32 data_0212c4cc;

#pragma thumb on
void func_020e05a8(UnkStruct_020e05a8 *p) {
    UnkTask_020e05a8 t;
    u32 e;
    void (*cb)(UnkTask_020e05a8 *t);

    for (;;) {
        func_020d5174(&t, 0, sizeof(t));
        e = func_020d83fc();
        while (p->cur == NULL) {
            func_020d6d2c(NULL);
        }
        t = *p->cur;
        func_020d8410(e);
        if (t.func != NULL) {
            t.result = t.func(&t);
        }
        e = func_020d83fc();
        cb = t.callback;
        data_0212c4ec[6] = 0;
        if (cb != NULL) {
            cb(&t);
        }
        if (data_0212c4cc == 0) {
            break;
        }
        p->cur = NULL;
        func_020d8410(e);
    }
    func_020d6bcc();
}
#pragma thumb reset
