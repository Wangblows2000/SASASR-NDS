#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8];
    u8 ent[4][3];   /* 0x08 */
    u8 f14;         /* 0x14 */
} UnkObj_02120304;

extern UnkObj_02120304 *sWork_util_edit_addr;
void DWCUtilEditAddr_DrawDigits(void);

void DWCUtilEditAddr_StripLeadingZeros(void) {
    u8 *e;
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        e = sWork_util_edit_addr->ent[i];
        for (j = 0; j < 3; j++) {
            if (e[j] != '0' && e[j] != ' ' && e[j] != 0) {
                break;
            }
            e[j] = (j == 2) ? '0' : ' ';
        }
    }
    DWCUtilEditAddr_DrawDigits();
}

#pragma thumb reset
