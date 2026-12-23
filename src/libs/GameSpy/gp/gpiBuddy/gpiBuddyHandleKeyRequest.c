#include <nitro/types.h>

#pragma thumb on

extern char data_021102d8[];
int gpiSaveKeysToBuffer(void *p, char **out);
int gpiSendBuddyMessage(void *p, int a1, int a2, const char *a3, int a4, int a5);
int strcmp(const char *a, const char *b);
void gsifree(void *buf);

typedef struct {
    u8 pad[0x10];
    int v;
} Arg_020a5214;

int gpiBuddyHandleKeyRequest(void *p, Arg_020a5214 *a1) {
    char *s;
    int r;
    r = gpiSaveKeysToBuffer(p, &s);
    if (r != 0)
        return r;
    if (s == 0)
        s = data_021102d8;
    r = gpiSendBuddyMessage(p, a1->v, 0x69, s, 0xb00, 0);
    if (r != 0)
        return r;
    {
        char *t = s;
        if (strcmp(t, data_021102d8) != 0)
            gsifree(t);
    }
    return 0;
}

#pragma thumb reset
