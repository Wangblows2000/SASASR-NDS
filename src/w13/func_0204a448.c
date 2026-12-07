#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x788]; u32 f788; } UnkStruct_0204a448;
extern void *data_027e018c;
s32 func_02042fb8(void *);
void *func_02042ec8(void *);
void func_02043aec(void *);
void func_0204445c(void *);
void func_0204a6e4(UnkStruct_0204a448 *);
void func_0204a7d4(UnkStruct_0204a448 *);
void func_0204a448(UnkStruct_0204a448 *o) {
    if (func_02042fb8(data_027e018c) == 1) {
        func_0204a6e4(o);
    } else if (func_02042fb8(data_027e018c) == 2) {
        func_0204a7d4(o);
    } else if (func_02042fb8(data_027e018c) == 3) {
        if (*(u32 *)0x02fffc3c > o->f788 + 0x708) {
            func_02043aec(func_02042ec8(data_027e018c));
            o->f788 = *(u32 *)0x02fffc3c;
        }
        func_0204445c(func_02042ec8(data_027e018c));
    }
}
#pragma thumb reset
