#include <nitro/types.h>

typedef struct UnkStruct_Sock {
    u8 pad[0xac];
    s16 flags;
    u8 pad2[0xa];
    struct UnkStruct_Sock *next;
} UnkStruct_Sock;

extern UnkStruct_Sock *data_02121c44;
extern UnkStruct_Sock *data_02121bdc;
extern void *data_02121c48;
u32 func_020d83fc(void);
void func_020d8410(u32 e);
void func_020b8174(UnkStruct_Sock *s);

#pragma thumb on

s32 func_020b84ac(void) {
    UnkStruct_Sock *s;
    u32 e;

    for (;;) {
        e = func_020d83fc();
        for (s = data_02121c44; s != NULL; s = s->next) {
            if (s != data_02121bdc && !(s->flags & 0x10)) {
                break;
            }
        }
        func_020d8410(e);
        if (s == NULL) {
            break;
        }
        func_020b8174(s);
    }
    s = data_02121c44;
    if (s == NULL || (s == data_02121bdc && s->next == NULL)) {
        if (data_02121c48 == NULL) {
            return 0;
        }
    }
    return -26;
}

#pragma thumb reset
