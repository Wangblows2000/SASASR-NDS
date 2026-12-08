#include <nitro/types.h>
#include <w31/ctx450.h>

#pragma thumb on

void func_02075758(s32, s32);
void func_02090a0c(void);

void func_020909c0(s32 err, s32 code) {
    if (data_02120450 == 0 || err == 0) {
        return;
    }
    func_02075758(err, code);
    if (data_02120450->cb) {
        data_02120450->cb(err, 0, data_02120450->unk18);
    }
    func_02090a0c();
}

#pragma thumb reset
