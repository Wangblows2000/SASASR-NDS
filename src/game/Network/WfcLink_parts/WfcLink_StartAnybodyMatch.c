// bss: 0x02117838-0x02117844
#include <nitro/types.h>
#include "game/Network/WfcLink.h"
#include "libs/DWC/main/dwc_main.h"
#include "libs/DWC/match/dwc_match.h"

typedef struct UnkStruct_0210817c UnkStruct_0210817c;

struct UnkStruct_0210817c {
    u32 f0;
    u32 f4;
};

/* w55: large wireless object (ctor WfcLink_ctor), singleton at sWfcLinkState.f4. */

#pragma thumb on

WfcLinkStatics sWfcLinkState = {0};

void WfcLink_StartAnybodyMatch(WfcLink *p, u8 *arg) {
    p->matchMode = 0;
    DWC_AddMatchKeyString(0, &data_021081e4, (*(UnkStruct_0210817c *)&sWfcMatchKeyStrings).f4);
    sWfcLinkState.intKey = *(vu32 *)DSSHARED(0x02fffc3c);
    DWC_AddMatchKeyInt(0, &data_021081ec, (u32)&sWfcLinkState.intKey);
    DWC_AddMatchKeyInt(0, &data_021081c4, (u32)&sWfcLinkState);
    DWC_AddMatchKeyString(0, &data_021081d0, (*(UnkStruct_0210817c *)&sWfcMatchKeyStrings).f0);
    if (!DWC_ConnectToAnybodyAsync(2, *arg, (u32)&data_021081f4, (u32)WfcLink_OnAnybodyMatchConnected, 0, (u32)WfcLink_OnNewClient, 0, (u32)WfcLink_EvaluateAnybodyMatch, 0, (u32)WfcLink_OnConnectionAttempt, 0, 0)) {
        if (WfcLink_PollError((UnkStruct_02044088 *)p)) {
            WfcLink_HandleError(p);
        }
        return;
    }
    p->base.state = 6;
    if (WfcLink_PollError((UnkStruct_02044088 *)p)) {
        WfcLink_HandleError(p);
    }
}

#pragma thumb reset
