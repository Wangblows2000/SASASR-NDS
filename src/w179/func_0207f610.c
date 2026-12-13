#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0xe8]; } UnkStruct_0207f610;
s32 func_0207c184(UnkStruct_0207f610 *p);
void func_020d86f4(void);
void func_02088dc0(UnkStruct_0207f610 *p);

void func_0207f610(void) {
    UnkStruct_0207f610 buf;
    if (func_0207c184(&buf) != 1) {
        func_020d86f4();
    }
    func_02088dc0(&buf);
}

#pragma thumb reset
