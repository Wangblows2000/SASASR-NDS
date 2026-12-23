#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad[0x50]; s32 active; } UnkStruct_02121dd8;
extern UnkStruct_02121dd8 wfailed;
extern u32 kArpIntervals_network[];
void send_arprequest(s32 a);
void OS_Sleep(s32 ms);
s32 inq_arpcache(s32 a);

s32 arprequest(s32 a) {
    u32 i;
    u32 j;
    s32 r;
    for (i = 0; i < 6; i++) {
        send_arprequest(a);
        for (j = 0; j < kArpIntervals_network[i] / 100; j++) {
            if (wfailed.active == 0) return 0;
            OS_Sleep(100);
            r = inq_arpcache(a);
            if (r != 0) return r;
        }
    }
    return 0;
}

#pragma thumb reset
