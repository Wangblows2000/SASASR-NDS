#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[4]; u8 f4; } UnkMsg_0204a104;
extern void *data_027e018c;
u8 *func_02043154(void *);
void func_02042850(u8 *, UnkMsg_0204a104 *);
void func_020414d4(u8 *, UnkMsg_0204a104 *);
void func_0204a104(void *o, UnkMsg_0204a104 *m) {
    switch (m->f4) {
    case 1:
        func_02042850(func_02043154(data_027e018c), m);
        break;
    case 2:
        func_020414d4(func_02043154(data_027e018c) + 0x440, m);
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    }
}
#pragma thumb reset
