#include <nitro/types.h>
#include "base.h"

typedef struct Slot Slot;

struct Slot {
    u8 id;
    u8 flag;
    u16 unk2;
    char *name;
    u32 unk8;
};

#pragma thumb on

extern Slot sGameMatchKeys_dwc_match[];

s32 strcmp(const char *, const char *);
u32 DWCi_GetNewMatchKeyID(void);
void DWC_Free(s32, void *, s32);
void *DWC_Alloc(s32, u32);
u32 strlen(const char *);
char *strcpy(char *, const char *);
void DWCi_StopMatchingWithError(s32, s32);
void qr2_register_keyA(u32, char *);

u32 DWC_AddMatchKeyString(u32 id, const char *name, u32 a2) {
    u32 i;
    if (name == NULL || a2 == 0) {
        return 0;
    }
    if (id >= 100 && sGameMatchKeys_dwc_match[(u32)(id - 100)].id != 0) {
        if (sGameMatchKeys_dwc_match[(u32)(id - 100)].name != NULL && strcmp(sGameMatchKeys_dwc_match[(u32)(id - 100)].name, name) != 0) {
            return 0;
        }
    } else {
        id = DWCi_GetNewMatchKeyID();
        if (id == 0) {
            return 0;
        }
    }
    i = id - 100;
    sGameMatchKeys_dwc_match[i].id = id;
    sGameMatchKeys_dwc_match[i].flag = 1;
    sGameMatchKeys_dwc_match[i].unk2 = 0;
    if (sGameMatchKeys_dwc_match[i].name != NULL) {
        DWC_Free(4, sGameMatchKeys_dwc_match[i].name, 0);
    }
    sGameMatchKeys_dwc_match[i].name = DWC_Alloc(4, strlen(name) + 1);
    if (sGameMatchKeys_dwc_match[i].name == NULL) {
        DWCi_StopMatchingWithError(9, -80001);
        return 0;
    }
    strcpy(sGameMatchKeys_dwc_match[i].name, name);
    sGameMatchKeys_dwc_match[i].unk8 = a2;
    qr2_register_keyA(id, sGameMatchKeys_dwc_match[i].name);
    return id;
}

#pragma thumb reset
