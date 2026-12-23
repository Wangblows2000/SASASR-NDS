#include <nitro/types.h>

#pragma thumb on

typedef struct UnkMgr_020b2764 {
    u8 pad[0x10];
    s32 f10;
    u8 pad14[8];
    s32 f1c;
    u8 pad20[0x24];
    void (*cb)(struct UnkMgr_020b2764 *m, s32 ev, void *p, void *arg);
    void *arg;
} UnkMgr_020b2764;

void ProcessIncomingReplies(UnkMgr_020b2764 *m, s32 a);
void TimeoutOldQueries(UnkMgr_020b2764 *m);
void QueueNextQueries(UnkMgr_020b2764 *m);

void SBQueryEngineThink(UnkMgr_020b2764 *m) {
    if (m->f10 == 0) {
        return;
    }
    ProcessIncomingReplies(m, 0);
    TimeoutOldQueries(m);
    if (m->f1c > 0) {
        QueueNextQueries(m);
    }
    if (m->f10 == 0) {
        m->cb(m, 2, 0, m->arg);
    }
}

#pragma thumb reset
