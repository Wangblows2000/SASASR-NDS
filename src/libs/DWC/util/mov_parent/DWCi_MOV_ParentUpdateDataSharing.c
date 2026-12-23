#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

s32 DWCi_MOV_WH_GetSystemState(void);
void DWCi_MOV_WH_ParentConnect(s32 a, u16 b, u16 c);
void DWCi_MOV_ParentExchangeData(u16 a, u16 b, void *src);
void DWCi_MOV_ParentProcessReceivedData(void);
u16 DWCi_MOV_ParentGetChildCommand(void);

#define W sWork_mov_parent
#define F200(w) (*(u16 *)((u8 *)(w) + 0x200))

void DWCi_MOV_ParentUpdateDataSharing(void) {
    switch (DWCi_MOV_WH_GetSystemState()) {
    case 1:
        DWCi_MOV_WH_ParentConnect(4, (u16)(W->f648 + 1), W->f64a);
        return;
    case 4:
    case 5:
    case 6:
        DWCi_MOV_ParentExchangeData(0, F200(W), (u8 *)W->faa4 + (F200(W) % 16) * 64);
        DWCi_MOV_ParentProcessReceivedData();
        if (W->fa90 == 0x1b) {
            return;
        }
        if (W->f204 > 0x1e0) {
            W->fa90 = 0x1b;
            return;
        }
        if (DWCi_MOV_ParentGetChildCommand() == 0x10 || DWCi_MOV_ParentGetChildCommand() == 0x20) {
            DWCi_MOV_ParentGetChildCommand();
            W->fa90 = 10;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0x40) {
            W->fa90 = 11;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0xff) {
            W->fa90 = 0x1b;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0x50) {
            W->fa90 = 0x15;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0x60) {
            W->fa90 = 0x18;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0x70) {
            W->fa90 = 0x1b;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0) {
            W->fa90 = 8;
        } else if (DWCi_MOV_ParentGetChildCommand() == 0xbd) {
            W->fa90 = 9;
        } else {
            W->fa90 = 0x1f;
        }
        return;
    }
}

#pragma thumb reset
