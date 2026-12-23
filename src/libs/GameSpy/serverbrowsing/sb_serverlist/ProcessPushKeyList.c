#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 key;
    s32 type;
} UnkEnt_020b46dc;

typedef struct {
    u8 pad0[8];
    void *list;
} UnkStruct_020b46dc;

void FreeKeyList(UnkStruct_020b46dc *o);
void *ArrayNew(int a, int n, int c);
int NTSLengthSB(u8 *s, int n);
u32 SBRefStr(UnkStruct_020b46dc *o, u8 *s);
void ArrayAppend(void *l, UnkEnt_020b46dc *e);

int ProcessPushKeyList(UnkStruct_020b46dc *o, u8 *p, int n) {
    UnkEnt_020b46dc item;
    int len;
    int cnt;
    int i;
    cnt = *p;
    p++;
    n--;
    if (o->list != 0) {
        FreeKeyList(o);
    }
    o->list = ArrayNew(8, cnt, 0);
    if (o->list == 0) {
        return 5;
    }
    for (i = 0; i < cnt; i++) {
        if (n < 2) {
            return 4;
        }
        len = NTSLengthSB(p + 1, n - 1);
        if (len == -1) {
            return 4;
        }
        item.type = *p;
        item.key = SBRefStr(o, p + 1);
        ArrayAppend(o->list, &item);
        p += len + 1;
        n -= len + 1;
    }
    return 0;
}

#pragma thumb reset
