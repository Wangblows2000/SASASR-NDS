#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80[0xa9 - 0x80];
    u8 fa9;
    u8 pad_aa[0xcc - 0xaa];
    void *fcc;
    void *fd0;
    s32 fd4;
} UnkStruct_0205c390;

u32 iSAL1_Channel_GetState(void *o);
u32 iSAL1_Streamer_GetState(void *o);

BOOL iSAL2_Sounder_IsPlaying(UnkStruct_0205c390 *p) {
    if (p->fd4 == 0) {
        return FALSE;
    }
    if (p->f7c == 1) {
        if (p->fa9 == 1) {
            return TRUE;
        }
        if (p->fd4 == 1) {
            if (p->fcc == NULL) {
                return FALSE;
            }
            switch (iSAL1_Channel_GetState(p->fcc)) {
            case 0:
            case 1:
            case 2:
                return FALSE;
            case 4:
            case 6:
                return TRUE;
            case 3:
            case 5:
                break;
            }
        } else if (p->fd4 == 2) {
            if (p->fd0 == NULL) {
                return FALSE;
            }
            switch (iSAL1_Streamer_GetState(p->fd0)) {
            case 0:
            case 1:
            case 2:
            case 10:
                return FALSE;
            case 3:
            case 4:
            case 6:
            case 7:
            case 8:
            case 9:
                return TRUE;
            case 5:
                break;
            }
        }
    }
    return TRUE;
}

#pragma thumb reset
