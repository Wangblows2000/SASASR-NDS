#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1c];
    u8 f1c;
} UnkWork_02086a54;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_02086a54 *f4;
} UnkStruct_02086a54;

extern UnkStruct_02086a54 sState_util_connection;

void DWCUtilSound_PlaySe(s32 se);
void DWCUtilConnection_UpdateCursor(void);

void DWCUtilConnection_MoveCursor(s32 dir) {
    BOOL snd = TRUE;
    u8 col;
    s32 t;

    switch (sState_util_connection.f0) {
    case 0:
        sState_util_connection.f4->f1c = 0;
        if (dir == 0) {
            sState_util_connection.f0 = 2;
        } else if (dir == 2) {
            sState_util_connection.f0 = 1;
        } else if (dir == 1) {
            sState_util_connection.f0 = 3;
        } else {
            sState_util_connection.f0 = 4;
        }
        break;
    case 1:
        sState_util_connection.f4->f1c = 1;
        if (dir == 0) {
            sState_util_connection.f0 = 0;
        } else if (dir == 2) {
            sState_util_connection.f0 = 2;
        } else if (dir == 1) {
            sState_util_connection.f0 = 3;
        } else {
            sState_util_connection.f0 = 5;
        }
        break;
    case 2:
        sState_util_connection.f4->f1c = 2;
        if (dir == 0) {
            sState_util_connection.f0 = 1;
        } else if (dir == 2) {
            sState_util_connection.f0 = 0;
        } else if (dir == 1) {
            sState_util_connection.f0 = 3;
        } else {
            sState_util_connection.f0 = 6;
        }
        break;
    case 3:
        col = sState_util_connection.f4->f1c;
        t = col + 4;
        if (dir == 1) {
            sState_util_connection.f0 = t;
        } else if (dir == 3) {
            sState_util_connection.f0 = col;
        } else {
            snd = FALSE;
        }
        break;
    case 4:
        col = 0;
        sState_util_connection.f4->f1c = col;
        if (dir == 0) {
            sState_util_connection.f0 = 6;
        } else if (dir == 2) {
            sState_util_connection.f0 = 5;
        } else if (dir == 1) {
            sState_util_connection.f0 = col;
        } else {
            sState_util_connection.f0 = 3;
        }
        break;
    case 5:
        col = 1;
        sState_util_connection.f4->f1c = col;
        if (dir == 0) {
            sState_util_connection.f0 = 4;
        } else if (dir == 2) {
            sState_util_connection.f0 = 6;
        } else if (dir == 1) {
            sState_util_connection.f0 = col;
        } else {
            sState_util_connection.f0 = 3;
        }
        break;
    case 6:
        col = 2;
        sState_util_connection.f4->f1c = col;
        if (dir == 0) {
            sState_util_connection.f0 = 5;
        } else if (dir == 2) {
            sState_util_connection.f0 = 4;
        } else if (dir == 1) {
            sState_util_connection.f0 = col;
        } else {
            sState_util_connection.f0 = 3;
        }
        break;
    }
    if (snd) {
        DWCUtilSound_PlaySe(8);
        DWCUtilConnection_UpdateCursor();
    }
}

#pragma thumb reset
