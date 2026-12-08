#include <nitro/types.h>

typedef struct UnkStruct_Sock {
    u8 pad[0xb8];
    struct UnkStruct_Sock *next;
} UnkStruct_Sock;

u32 func_020d83fc(void);
void func_020d8410(u32 e);

#pragma thumb on

UnkStruct_Sock **func_020b895c(UnkStruct_Sock **p, UnkStruct_Sock *s) {
    u32 e = func_020d83fc();

    while (*p != NULL) {
        if (*p == s) {
            func_020d8410(e);
            return p;
        }
        p = &(*p)->next;
    }
    func_020d8410(e);
    return NULL;
}

#pragma thumb reset
