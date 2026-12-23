#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 list; } UnkStruct_020af978_g;

extern UnkStruct_020af978_g sStatics_natneg;
s32 ArrayLength(s32);
void *ArrayNth(s32, s32);
void ArrayRemoveAt(s32, s32);

void RemoveNegotiator(void *p) {
    s32 i;
    for (i = 0; i < ArrayLength(sStatics_natneg.list); i++) {
        if (p == ArrayNth(sStatics_natneg.list, i)) {
            ArrayRemoveAt(sStatics_natneg.list, i);
            return;
        }
    }
}

#pragma thumb reset
