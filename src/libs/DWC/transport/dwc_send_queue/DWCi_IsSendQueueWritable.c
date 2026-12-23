#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02120d54 {
    u32 unk0;
    s32 size;
} UnkStruct_02120d54;

extern UnkStruct_02120d54 sSendQueue_dwc_send_queue;

BOOL DWCi_IsSendQueueWritable(void) {
    if (sSendQueue_dwc_send_queue.size < 0x6000) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
