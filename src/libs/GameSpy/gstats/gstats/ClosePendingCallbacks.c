#include <nitro/types.h>
#include "w36/gs.h"

#pragma thumb on

typedef struct {
    char c[0x10];
} Key_020ac85c;

extern const Key_020ac85c data_020fdfd4;
extern char sProjectAphexKey_gstats[];
extern char *sXcodeKey_gstats;

void xcode_buf(char *buf, s32 len);
void ArrayFree(void *q);

void ClosePendingCallbacks(void) {
    s32 i;
    if (sState_gstats.list != 0) {
        for (i = ArrayLength(sState_gstats.list) - 1; i >= 0; i--) {
            Key_020ac85c k = data_020fdfd4;
            {
                Key_020ac85c t = k;
                sXcodeKey_gstats = sProjectAphexKey_gstats;
                xcode_buf(t.c, 0xf);
                CallReqCallback(i, 0, 0, t.c, 0);
            }
        }
        ArrayFree(sState_gstats.list);
        sState_gstats.list = 0;
    }
}

#pragma thumb reset
