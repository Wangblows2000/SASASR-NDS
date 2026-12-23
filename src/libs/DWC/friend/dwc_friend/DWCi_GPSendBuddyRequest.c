/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_dwc_friend[];
extern u8 data_0210ebac[];
s32 gpSendBuddyRequestA();
s32 DWCi_HandleGPError_dwc_friend();

s32 DWCi_GPSendBuddyRequest(s32 p0) {
    s32 t0 = gpSendBuddyRequestA(*(u32 *)((u8 *)*(u32 *)((u8 *)sWork_dwc_friend + 0xc) + 0x4), p0, data_0210ebac);
    DWCi_HandleGPError_dwc_friend();
    return t0;
}

#pragma thumb reset
