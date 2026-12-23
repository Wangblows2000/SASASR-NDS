#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020a0c64 {
    u8 pad0[0x10];
    s32 state;          /* 0x010 */
    u8 pad14[0x3c - 0x14];
    s32 unk3C;          /* 0x03c */
    u8 pad40[0x4c - 0x40];
    s32 sock;           /* 0x04c */
    u8 pad50[0x120 - 0x50];
    s32 done;           /* 0x120 */
    u8 pad124[0x12c - 0x124];
    void *unk12C;       /* 0x12c */
    u8 pad130[0x150 - 0x130];
    s32 busy;           /* 0x150 */
} UnkStruct_020a0c64;

void ghiDoSocketInit(UnkStruct_020a0c64 *c);
void ghiDoHostLookup(UnkStruct_020a0c64 *c);
void ghiDoLookupPending(UnkStruct_020a0c64 *c);
void ghiDoConnecting(UnkStruct_020a0c64 *c);
void ghiDoSecuringSession(UnkStruct_020a0c64 *c);
void ghiDoSendingRequest(UnkStruct_020a0c64 *c);
void ghiDoPosting(UnkStruct_020a0c64 *c);
void ghiDoWaiting(UnkStruct_020a0c64 *c);
void ghiDoReceivingStatus(UnkStruct_020a0c64 *c);
void ghiDoReceivingHeaders(UnkStruct_020a0c64 *c);
void ghiDoReceivingFile(UnkStruct_020a0c64 *c);
void ghiRedirectConnection(UnkStruct_020a0c64 *c);
BOOL CanReceiveOnSocket(s32 sock);
void ghiHandleStatus(UnkStruct_020a0c64 *c);
void ghiCallCompletedCallback(UnkStruct_020a0c64 *c);
BOOL ghiFreeConnection(UnkStruct_020a0c64 *c);

s32 ghiProcessConnection(UnkStruct_020a0c64 *c) {
    s32 done;
    if (c->busy != 0) {
        return 0;
    }
    c->busy = 1;
    if (c->state == 0) {
        ghiDoSocketInit(c);
    }
    if (c->state == 1) {
        ghiDoHostLookup(c);
    }
    if (c->state == 2) {
        ghiDoLookupPending(c);
    }
    if (c->state == 3) {
        ghiDoConnecting(c);
    }
    if (c->state == 4) {
        ghiDoSecuringSession(c);
    }
    if (c->state == 5) {
        ghiDoSendingRequest(c);
    }
    if (c->state == 6) {
        ghiDoPosting(c);
    }
    if (c->state == 7) {
        ghiDoWaiting(c);
    }
    if (c->state == 8) {
        ghiDoReceivingStatus(c);
    }
    if (c->state == 9) {
        ghiDoReceivingHeaders(c);
    }
    if (c->state == 10) {
        ghiDoReceivingFile(c);
    }
    if (c->unk12C != NULL) {
        ghiRedirectConnection(c);
    }
    done = c->done;
    if (c->unk3C == 0x12 && done == 0 && !CanReceiveOnSocket(c->sock)) {
        c->done = 1;
    }
    if (c->done != 0) {
        ghiHandleStatus(c);
        ghiCallCompletedCallback(c);
        ghiFreeConnection(c);
    } else {
        c->busy = 0;
    }
    return done;
}

#pragma thumb reset
