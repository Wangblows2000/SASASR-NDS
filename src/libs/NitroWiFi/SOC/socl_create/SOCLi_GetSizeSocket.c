#include <nitro/types.h>

typedef struct {
    u16 f0;
    u16 rcvBuf;
    u16 f4;
    u16 sndBuf;
    u16 rcvBuf2;
    u16 sndBuf2;
    u16 sndBuf3;
    u16 fe;
    u8 rcvInfo[4];
    u8 sndInfo[4];
} UnkStruct_020b722c;

s32 SOCLi_RoundUp4(u16 size);
s32 SOCLi_GetSizeCommandPipe(void *p);

#pragma thumb on

s32 SOCLi_GetSizeSocket(UnkStruct_020b722c *cfg) {
    s32 size = 0xbc;

    if (cfg->rcvBuf != 0) {
        size += 0x114;
        size += SOCLi_RoundUp4(cfg->rcvBuf);
        size += SOCLi_RoundUp4(cfg->rcvBuf2);
        size += SOCLi_GetSizeCommandPipe(cfg->rcvInfo);
    }
    if (cfg->sndBuf != 0) {
        size += 0x110;
        size += SOCLi_RoundUp4(cfg->sndBuf);
        size += SOCLi_RoundUp4(cfg->sndBuf2);
        size += SOCLi_RoundUp4(cfg->sndBuf3);
        size += SOCLi_GetSizeCommandPipe(cfg->sndInfo);
    }
    return size;
}

#pragma thumb reset
