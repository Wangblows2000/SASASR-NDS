#include <nitro/types.h>

#pragma thumb on

typedef void (*DbgCb)(s32 type, s32 cat, s32 level, const char *fmt, char *ap);

typedef struct {
    DbgCb cb;
    s32 init;
} UnkStruct_02120e08;

extern UnkStruct_02120e08 data_02120e08;
extern u8 data_02120e10[];
extern u8 data_02120e28[][5];

void func_0209c0a8(void *m);
void func_0209c0b0(void *m);
void func_0209c0b8(void *m);
void func_0209c504(s32 type, s32 cat, s32 level, const char *fmt, char *ap);

void func_0209c508(s32 type, s32 cat, s32 level, const char *fmt, char *ap) {
    if (data_02120e08.init == 0) {
        data_02120e08.init = 1;
        func_0209c0a8(data_02120e10);
    }
    func_0209c0b0(data_02120e10);
    if (data_02120e28[type][cat] & level) {
        if (data_02120e08.cb != 0) {
            data_02120e08.cb(type, cat, level, fmt, ap);
        } else {
            func_0209c504(type, cat, level, fmt, ap);
        }
    }
    func_0209c0b8(data_02120e10);
}

#pragma thumb reset
