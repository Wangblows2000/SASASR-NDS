#include <nitro/types.h>
#include "w34/nn.h"

#pragma thumb on

extern char data_0210f4fc[];
extern char data_0210f644[];

typedef struct {
    char c[16];
} UnkName_0209e930;

typedef struct {
    u8 pad0[0x10];
    UnkName_0209e930 name;
    u8 pad20[0x3c - 0x20];
} UnkKey_0209e930;

s32 gsUdpMsgHandlerCompare2(const void *a, const void *b);

s32 gsUdpEngineRemoveMsgHandler(const char *name) {
    W34Nn *nn = gsUdpEngineGetEngine();
    UnkKey_0209e930 key;
    s32 idx;
    if (nn->init == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (name == 0 || name[0] == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f644);
        return 10;
    }
    key.name = *(const UnkName_0209e930 *)name;
    idx = ArraySearch(nn->list, &key, gsUdpMsgHandlerCompare2, 0, 0);
    if (idx != -1) {
        ArrayDeleteAt(nn->list, idx);
    }
    return 0;
}

#pragma thumb reset
