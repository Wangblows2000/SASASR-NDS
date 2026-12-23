#include <nitro/types.h>
#include "base.h"

typedef struct SOCSockAddrIn SOCSockAddrIn;

struct SOCSockAddrIn {
    /* 000 */ u8 len;
    /* 001 */ u8 family;  /* 2 = internet */
    /* 002 */ u16 port;  /* network byte order */
    /* 004 */ u32 addr;  /* network byte order */
};

#pragma thumb on

void DefaultDumpCallBack_gfd_FrameTexVramMan(s32 i, u32 start, u32 end, u32 attr, u32 used, SOCSockAddrIn *acc);
void NNS_GfdDumpFrmTexVramManagerEx(void (*cb)(s32, u32, u32, u32, u32, SOCSockAddrIn *), SOCSockAddrIn *arg);

void NNS_GfdDumpFrmTexVramManager(void) {
    SOCSockAddrIn acc;
    __clear(&acc, sizeof(acc));
    NNS_GfdDumpFrmTexVramManagerEx(DefaultDumpCallBack_gfd_FrameTexVramMan, &acc);
}

#pragma thumb reset
