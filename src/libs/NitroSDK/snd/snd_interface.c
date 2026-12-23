#include <nitro/types.h>
#include "libs/NitroSDK/snd/snd_interface.h"
#include "libs/NitroSDK/snd/snd_alarm.h"
#include "libs/NitroSDK/snd/snd_command.h"

#pragma thumb on

void SND_StopSeq(s32 p0) {
    PushCommand_impl(1, p0, 0, 0, 0);
}

void SND_PrepareSeq(s32 p0, s32 p1, s32 p2, s32 p3) {
    PushCommand_impl(2, p0, p1, p2, p3);
}

void SND_StartPreparedSeq(s32 p0) {
    PushCommand_impl(3, p0, 0, 0, 0);
}

void SND_SetPlayerTempoRatio(s32 p0, s32 p1) {
    SNDi_SetPlayerParam(p0, 0x1a, p1, 2);
}

void SND_SetPlayerVolume(s32 p0, s32 p1) {
    SNDi_SetPlayerParam(p0, 6, p1, 2);
}

void SND_SetPlayerChannelPriority(s32 p0, s32 p1) {
    SNDi_SetPlayerParam(p0, 4, p1, 1);
}

void SND_SetTrackPitch(s32 p0, s32 p1, s32 p2) {
    SNDi_SetTrackParam(p0, p1, 0xc, p2, 2);
}

void SND_SetTrackAllocatableChannel(s32 p0, s32 p1, s32 p2) {
    PushCommand_impl(9, p0, p1, p2, 0);
}

void SND_StartTimer(s32 p0, s32 p1, s32 p2, s32 p3) {
    PushCommand_impl(0xc, p0, p1, p2, p3);
}

void SND_StopTimer(u32 a, u32 b, u32 mask, u32 d) {
    s32 i;
    u32 m = mask;
    for (i = 0; i < 8 && m != 0; i++, m >>= 1) {
        if (m & 1) {
            SNDi_IncAlarmId(i);
        }
    }
    PushCommand_impl(0xd, a, b, mask, d);
}

void SND_SetupAlarm(u32 a, u32 b, u32 c, u32 d, u32 e) {
    PushCommand_impl(0x12, a, b, c, SNDi_SetAlarmHandler(a, d, e));
}

void SND_LockChannel(s32 p0, s32 p1) {
    PushCommand_impl(0x1a, p0, p1, 0, 0);
}

void SND_UnlockChannel(s32 p0, s32 p1) {
    PushCommand_impl(0x1b, p0, p1, 0, 0);
}

void SND_SetChannelTimer(s32 p0, s32 p1) {
    PushCommand_impl(0x13, p0, p1, 0, 0);
}

void SND_SetChannelVolume(s32 p0, s32 p1, s32 p2) {
    PushCommand_impl(0x14, p0, p1, p2, 0);
}

void SND_SetChannelPan(s32 p0, s32 p1) {
    PushCommand_impl(0x15, p0, p1, 0, 0);
}

void SND_SetupChannelPcm(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j) {
    PushCommand_impl(0xe, i << 16 | a, c, g << 24 | h << 22 | f, d << 26 | b << 24 | j << 16 | e);
}

void SND_InvalidateSeqData(s32 p0, s32 p1) {
    PushCommand_impl(0x1e, p0, p1, 0, 0);
}

void SND_InvalidateBankData(s32 p0, s32 p1) {
    PushCommand_impl(0x1f, p0, p1, 0, 0);
}

void SND_InvalidateWaveData(s32 p0, s32 p1) {
    PushCommand_impl(0x20, p0, p1, 0, 0);
}

void SND_SetOutputSelector(s32 p0, s32 p1, s32 p2, s32 p3) {
    PushCommand_impl(0x19, p0, p1, p2, p3);
}

void SNDi_SetPlayerParam(s32 p0, s32 p1, s32 p2, s32 p3) {
    PushCommand_impl(6, p0, p1, p2, p3);
}

void SNDi_SetTrackParam(u32 a, u32 b, u32 c, u32 d, u32 e) {
    PushCommand_impl(7, a | (e << 24), b, c, d);
}

void PushCommand_impl(u32 id, u32 a, u32 b, u32 c, u32 d) {
    SNDCommand *cmd = SND_AllocCommand(1);
    if (cmd != NULL) {
        cmd->id = id;
        cmd->arg[0] = a;
        cmd->arg[1] = b;
        cmd->arg[2] = c;
        cmd->arg[3] = d;
        SND_PushCommand(cmd);
    }
}
#pragma thumb reset

