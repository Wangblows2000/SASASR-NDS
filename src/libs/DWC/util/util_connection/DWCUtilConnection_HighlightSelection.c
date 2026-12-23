#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4[3];    /* 0x04 */
} UnkWork_0212032c;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

typedef struct {
    u8 v[4];
} UnkTab4_02086c9c;

extern UnkStruct_0212032c sState_util_connection;
extern UnkTab4_02086c9c kHighlightRows_util_connection;
extern UnkTab4_02086c9c kIconPalettes_util_connection;
void DWCUtilBg_TransferPaletteRow(void *p, s32 a, s32 b);
s32 DWCUtilConfig_GetStatus(void);
void DWCUtilObj_SetModeAndPalette(void *p, s32 a, s32 b, s32 c);

void DWCUtilConnection_HighlightSelection(void) {
    UnkTab4_02086c9c a = kHighlightRows_util_connection;
    UnkTab4_02086c9c b = kIconPalettes_util_connection;
    s32 s;
    if (sState_util_connection.f0 <= 3) {
        DWCUtilBg_TransferPaletteRow(sState_util_connection.f4->f0, a.v[sState_util_connection.f0], a.v[sState_util_connection.f0]);
        if (sState_util_connection.f0 != 3) {
            s = DWCUtilConfig_GetStatus();
            if (s > 2) {
                s = 3;
            }
            DWCUtilObj_SetModeAndPalette(sState_util_connection.f4->f4[sState_util_connection.f0], -1, 0, b.v[s]);
        }
    }
}

#pragma thumb reset
