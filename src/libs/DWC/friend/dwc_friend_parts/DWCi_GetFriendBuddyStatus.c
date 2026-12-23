#include <nitro/types.h>
#include "base.h"

typedef struct UnkCtx_0209023c UnkCtx_0209023c;

struct UnkCtx_0209023c {
    u32 unk0;
    u32 unk4;
};

#pragma thumb on

/* Declared as bytes (not as the struct of w31/ctx43c.h): with the struct the
 * compiler schedules the zero store of idx ahead of the ctx load. */
extern u8 sWork_dwc_friend[];
#define CTX (*(UnkCtx_0209023c **)(sWork_dwc_friend + 0xc))

BOOL DWCi_CheckLogin(void);
u32 DWCi_GetUserData(void);
s32 DWC_GetGsProfileId(u32, s32);
BOOL gpGetBuddyIndex(u32, s32, s32 *);
s32 gpGetBuddyStatus(u32, s32, void *);

BOOL DWCi_GetFriendBuddyStatus(s32 id, void *out) {
    BOOL ret = FALSE;
    s32 idx = 0;
    if (CTX == 0 || !DWCi_CheckLogin()) {
        return FALSE;
    }
    id = DWC_GetGsProfileId(DWCi_GetUserData(), id);
    if (id <= 0 || !gpGetBuddyIndex(CTX->unk4, id, &idx)) {
        if (id <= 0 || idx == -1) {
            ret = FALSE;
        } else {
            s32 r = gpGetBuddyStatus(CTX->unk4, idx, out);
            ret = FALSE;
            if (r == 0) {
                ret = TRUE;
            }
        }
    }
    return ret;
}

#pragma thumb reset
