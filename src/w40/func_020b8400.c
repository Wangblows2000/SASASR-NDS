#include <nitro/types.h>

extern void *data_02121c48;
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020b82d4(void);

#pragma thumb on

void func_020b8400(void) {
    void **head;
    u32 e;

    e = func_020d83fc();
    head = &data_02121c48;
    while (*head != NULL) {
        func_020b82d4();
    }
    func_020d8410(e);
}

#pragma thumb reset
