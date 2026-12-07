#include <nitro/types.h>

void func_0205f6fc(void *p);
void func_0205f6c0(void *p);

static inline void Delete_0205f550(void *p) {
    if (p != NULL) {
        func_0205f6fc(p);
        func_0205f6c0(p);
    }
}

void func_0205f550(void *p) {
    if (p != NULL) {
        Delete_0205f550(p);
    }
}
