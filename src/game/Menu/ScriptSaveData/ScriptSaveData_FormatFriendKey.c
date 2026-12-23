#include <nitro/types.h>
#include <w14/hwdiv.h>

#pragma thumb on
void ScriptSaveData_FormatFriendKey(u64 v, char *buf)
{
    s32 pos = 15;
    s32 i;
    pos--;
    buf[14] = 0;
    for (i = 0; i < 12; i++) {
        if (v < 0x80000000ULL) {
            HwDiv32_w14((u32)v, 10);
            s32 q = HwDivResult32_w14();
            HwDivWait_w14();
            v = q;
        } else {
            HwDiv64_w14(v, 10);
            v = HwDivResult64_w14();
            HwDivWait_w14();
        }
        buf[--pos] = (char)(W14_REM32 + '0');
        if (pos == 5 || pos == 10)
            buf[--pos] = '-';
    }
}
#pragma thumb reset
