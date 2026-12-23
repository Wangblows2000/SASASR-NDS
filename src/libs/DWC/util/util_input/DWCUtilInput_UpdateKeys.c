#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x30];
    u16 cont;   /* 0x30 */
    u16 trg;    /* 0x32 */
    u16 rpt;    /* 0x34 */
    u16 rel;    /* 0x36 */
} UnkPad_0208d728;

typedef struct {
    u32 f0;
    UnkPad_0208d728 *pad;
} UnkStruct_021203a8;

extern UnkStruct_021203a8 sInput_util_input;
extern u8 data_021203b0[];

void DWCUtilInput_UpdateKeys(void) {
    UnkPad_0208d728 *pad = sInput_util_input.pad;
    u16 raw = ((*(vu16 *)0x04000130 | *(vu16 *)0x02ffffa8) ^ 0x2fff) & 0x2fff;
    s32 noDown = ~((raw & 0x40) << 1);   /* up held: drop down */
    s32 noRight = ~((raw & 0x20) >> 1);  /* left held: drop right */
    u16 keys = raw & noDown & noRight;
    s32 i;

    pad->trg = (pad->cont ^ keys) & keys;
    sInput_util_input.pad->rel = pad->cont & (keys ^ pad->cont);
    sInput_util_input.pad->cont = keys;
    sInput_util_input.pad->rpt = sInput_util_input.pad->trg;
    for (i = 0; i < 14; i++) {
        u16 bit = 1 << i;
        if (!(keys & bit)) {
            data_021203b0[i] = 0;
        } else {
            u8 c;
            data_021203b0[i]++;
            c = *(volatile u8 *)&data_021203b0[i];
            if (c == 0x28) {
                sInput_util_input.pad->rpt |= bit;
            } else if (c == 0x2f) {
                sInput_util_input.pad->rpt |= bit;
                data_021203b0[i] = 0x28;
            }
        }
    }
}

#pragma thumb reset
