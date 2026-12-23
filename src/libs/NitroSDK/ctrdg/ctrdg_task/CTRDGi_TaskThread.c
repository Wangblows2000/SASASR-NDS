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

void MI_CpuFill8(void *dst, s32 v, u32 n);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void OS_SleepThread(void *q);
void OS_ExitThread(void);
extern u8 data_0212c4ec[];
extern u32 sTaskWork_ctrdg_task;

#pragma thumb on
void CTRDGi_TaskThread(UnkStruct_020e05a8 *p) {
    UnkTask_020e05a8 t;
    u32 e;
    void (*cb)(UnkTask_020e05a8 *t);

    for (;;) {
        MI_CpuFill8(&t, 0, sizeof(t));
        e = OS_DisableInterrupts();
        while (p->cur == NULL) {
            OS_SleepThread(NULL);
        }
        t = *p->cur;
        OS_RestoreInterrupts(e);
        if (t.func != NULL) {
            t.result = t.func(&t);
        }
        e = OS_DisableInterrupts();
        cb = t.callback;
        data_0212c4ec[6] = 0;
        if (cb != NULL) {
            cb(&t);
        }
        if (sTaskWork_ctrdg_task == 0) {
            break;
        }
        p->cur = NULL;
        OS_RestoreInterrupts(e);
    }
    OS_ExitThread();
}
#pragma thumb reset
