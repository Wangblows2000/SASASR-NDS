#include <nitro/types.h>

#pragma thumb on

typedef struct { s32 w[0x15]; } UnkStruct_020af928;
typedef struct { s32 list; } UnkStruct_020af928_g;

extern UnkStruct_020af928_g sStatics_natneg;
s32 ArrayNew(s32, s32, s32);
void ArrayAppend(s32, void *);
s32 ArrayLength(s32);
UnkStruct_020af928 *ArrayNth(s32, s32);

UnkStruct_020af928 *AddNegotiator(void) {
    UnkStruct_020af928 e = {0};
    if (sStatics_natneg.list == 0) {
        sStatics_natneg.list = ArrayNew(0x54, 4, 0);
    }
    ArrayAppend(sStatics_natneg.list, &e);
    return ArrayNth(sStatics_natneg.list, ArrayLength(sStatics_natneg.list) - 1);
}

#pragma thumb reset
