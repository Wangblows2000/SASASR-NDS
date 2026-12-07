#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[4]; char f4[1]; } UnkStruct_0204dcf4;
extern char data_02108470[];
s32 func_020d680c(char *, const char *, ...);
s32 func_020e378c(const char *);
BOOL func_0204dcf4(UnkStruct_0204dcf4 *o, s32 v) {
    s32 len;
    s32 q;
    s32 pos;
    s32 cnt;
    s32 i;
    if (v > 10000000000LL) {
        return FALSE;
    }
    if (v < 0) {
        return FALSE;
    }
    {
    char buf[11] = {0};
    func_020d680c(buf, data_02108470, v);
    len = func_020e378c(buf);
    q = (len - 1) / 3;
    if (q < 0) {
        q = 0;
    }
    pos = len + q;
    o->f4[pos--] = 0;
    cnt = 0;
    for (i = len - 1; i >= 0; i--) {
        o->f4[pos--] = buf[i];
        cnt++;
        if (cnt == 3) {
            o->f4[pos--] = ',';
            cnt = 0;
        }
    }
    }
    return TRUE;
}
#pragma thumb reset
