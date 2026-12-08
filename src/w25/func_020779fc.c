// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/rc4.h>

#pragma thumb on

void func_02077a78(s32 round, char *out, s32 len, const char *key, s32 keylen);
void func_02077aac(char *tmp, u8 *buf, s32 len);
void func_02077ad0(u8 *buf, s32 len, void *tmp2);

s32 func_020779fc(u8 *buf, s32 len, const char *key, s32 keylen) {
    char *tmp;
    void *tmp2;
    s32 i;
    tmp = func_02075b44(len / 2);
    if (tmp == NULL) {
        return -1;
    }
    tmp2 = func_02075b44(len);
    if (tmp2 == NULL) {
        func_02075b54(tmp);
        return -1;
    }
    for (i = 0; i < 2; i++) {
        func_02077a78(i, tmp, len, key, keylen);
        func_02077aac(tmp, buf, len);
        func_02077ad0(buf, len, tmp2);
    }
    func_02075b54(tmp);
    func_02075b54(tmp2);
    return 0;
}

#pragma thumb reset
