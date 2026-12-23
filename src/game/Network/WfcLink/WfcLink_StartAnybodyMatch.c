// bss: 0x02117838-0x02117844
#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
} UnkStruct_0210817c;

extern UnkStruct_0210817c sWfcMatchKeyStrings;
typedef struct {
    u32 f0;
    UnkStruct_wlobj *f4;
    u32 f8;
} UnkStruct_02117838;

UnkStruct_02117838 sWfcLinkState = {0};
extern u8 data_021081e4;
extern u8 data_021081ec;
extern u8 data_021081c4;
extern u8 data_021081d0;
extern u8 data_021081f4;
void WfcLink_OnNewClient(void);
void WfcLink_EvaluateAnybodyMatch(void);
void WfcLink_OnConnectionAttempt(void);
void WfcLink_OnAnybodyMatchConnected(void);
void DWC_AddMatchKeyString(s32 a, void *b, u32 c);
void DWC_AddMatchKeyInt(s32 a, void *b, void *c);
BOOL DWC_ConnectToAnybodyAsync(s32 a, u8 b, void *c, void (*d)(void), u32 e, void (*f)(void), u32 g, void (*h)(void), u32 i, void (*j)(void), u32 k, u32 l);
BOOL WfcLink_PollError(UnkStruct_wlobj *p);
void WfcLink_HandleError(UnkStruct_wlobj *p);

void WfcLink_StartAnybodyMatch(UnkStruct_wlobj *p, u8 *arg) {
    p->f31a8 = 0;
    DWC_AddMatchKeyString(0, &data_021081e4, sWfcMatchKeyStrings.f4);
    sWfcLinkState.f8 = *(vu32 *)0x02fffc3c;
    DWC_AddMatchKeyInt(0, &data_021081ec, &sWfcLinkState.f8);
    DWC_AddMatchKeyInt(0, &data_021081c4, &sWfcLinkState);
    DWC_AddMatchKeyString(0, &data_021081d0, sWfcMatchKeyStrings.f0);
    if (!DWC_ConnectToAnybodyAsync(2, *arg, &data_021081f4, WfcLink_OnAnybodyMatchConnected, 0, WfcLink_OnNewClient, 0, WfcLink_EvaluateAnybodyMatch, 0, WfcLink_OnConnectionAttempt, 0, 0)) {
        if (WfcLink_PollError(p)) {
            WfcLink_HandleError(p);
        }
        return;
    }
    p->f10 = 6;
    if (WfcLink_PollError(p)) {
        WfcLink_HandleError(p);
    }
}

#pragma thumb reset
