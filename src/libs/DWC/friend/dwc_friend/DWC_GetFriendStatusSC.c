#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 type;
    char str[0x100];
    char str2[0x10c];
} UnkInfo_0208f754;
BOOL DWCi_GetFriendBuddyStatus(u32, UnkInfo_0208f754 *);
s32 DWC_GetCommonValueString(const char *, char *, const char *, s32);
s32 strtoul(const char *, char **, s32);
void strcpy(char *, const char *);
BOOL DWCi_IsBuddyStatusLocked(UnkInfo_0208f754 *);
extern char data_0210eba4[];
extern char data_0210eba8[];

u8 DWC_GetFriendStatusSC(u32 a0, u8 *o1, u8 *o2, char *o3) {
    UnkInfo_0208f754 info;
    char tmp[4];
    u8 r;
    if (DWCi_GetFriendBuddyStatus(a0, &info)) {
        if (info.type == 6) {
            if (o1) {
                if (DWC_GetCommonValueString(data_0210eba4, tmp, info.str, '/') > 0) {
                    *o1 = strtoul(tmp, 0, 10);
                } else {
                    *o1 = 0;
                }
            }
            if (o2) {
                if (DWC_GetCommonValueString(data_0210eba8, tmp, info.str, '/') > 0) {
                    *o2 = strtoul(tmp, 0, 10);
                } else {
                    *o2 = 0;
                }
            }
        } else {
            if (o1) {
                *o1 = 0;
            }
            if (o2) {
                *o2 = 0;
            }
        }
        if (o3) {
            strcpy(o3, info.str2);
        }
        r = info.type;
        if (DWCi_IsBuddyStatusLocked(&info)) {
            r = 2;
        }
        return r;
    }
    if (o1) {
        *o1 = 0;
    }
    if (o2) {
        *o2 = 0;
    }
    return 0;
}

#pragma thumb reset
