/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 CPS_SocUse();
s32 CPS_SocDatagramMode();
extern u8 wfailed[];
s32 CPS_SocBind();
extern u8 data_021222fa[];
s32 dhcp_setcommon();
s32 pad_mem();
s32 CPS_SocWrite();
s32 CPS_SocRelease();

void dhcp_release_server(void) {
    CPS_SocUse();
    CPS_SocDatagramMode();
    CPS_SocBind(0x44, 0x43, *(u32 *)((u8 *)wfailed + 0x1c));
    s32 t0 = dhcp_setcommon(data_021222fa, 7);
    *(u8 *)t0 = 0xff;
    s32 t1 = pad_mem(0, 0x12c, (t0 + 0x1), ((t0 + 0x1) - (s32)data_021222fa));
    CPS_SocWrite(data_021222fa, (t1 - (s32)data_021222fa));
    CPS_SocRelease();
}

#pragma thumb reset
