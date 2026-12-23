#include <nitro/types.h>
#include "libs/NitroSDK/snd/snd_alarm.h"

#pragma thumb on
void SND_AlarmInit(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        sCallbackTable_snd_alarm[i].func = 0;
        sCallbackTable_snd_alarm[i].arg = 0;
        sCallbackTable_snd_alarm[i].id = 0;
    }
}

void SNDi_IncAlarmId(s32 p0) {
    *(u8 *)((u8 *)((s32)sCallbackTable_snd_alarm + ((s32)p0 * 0xc)) + 0x8) = (*(u8 *)((u8 *)((s32)sCallbackTable_snd_alarm + ((s32)p0 * 0xc)) + 0x8) + 0x1);
}

u8 SNDi_SetAlarmHandler(s32 idx, u32 a, u32 b) {
    SNDAlarmCallbackInfo *p = &sCallbackTable_snd_alarm[idx];
    p->func = (SNDAlarmHandler)a;
    p->arg = (void *)b;
    p->id++;
    return *(volatile u8 *)&p->id;
}

void SNDi_CallAlarmHandler(s32 p0) {
    if (((u32)(((s32)(s32)p0 >> 8) << 0x18) >> 0x18) == *(u8 *)((u8 *)((s32)sCallbackTable_snd_alarm + (((u32)((s32)p0 << 0x18) >> 0x18) * 0xc)) + 0x8)) {
        s32 t0 = *(u32 *)((s32)sCallbackTable_snd_alarm + (((u32)((s32)p0 << 0x18) >> 0x18) * 0xc));
        if (t0 != 0) {
            ((s32 (*)())t0)(*(u32 *)((u8 *)((s32)sCallbackTable_snd_alarm + (((u32)((s32)p0 << 0x18) >> 0x18) * 0xc)) + 0x4), t0, ((s32)sCallbackTable_snd_alarm + (((u32)((s32)p0 << 0x18) >> 0x18) * 0xc)), sCallbackTable_snd_alarm);
        }
    }
}

#pragma thumb reset

