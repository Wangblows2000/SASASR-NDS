#include <nitro/types.h>
#include <w24/mod2.h>

#pragma thumb on

void func_02072610(u8 *o);
void func_020712a8(void);

void func_02072e60(void) {
    W24FreeFn fr = ((W24Cfg *)(data_0211dc5c.ctx + 0x1108))->free;
    if (data_0211dc5c.obj != NULL) {
        func_02072610(data_0211dc5c.obj);
        fr(0, data_0211dc5c.obj, 0);
        data_0211dc5c.obj = NULL;
    }
    func_020712a8();
    if (data_0211dc5c.ctx != NULL) {
        if (*(void **)(data_0211dc5c.ctx + 0x1114) != NULL) {
            fr(0, *(void **)(data_0211dc5c.ctx + 0x1114), 0);
            *(void **)(data_0211dc5c.ctx + 0x1114) = NULL;
        }
        if (*(void **)(data_0211dc5c.ctx + 0x1118) != NULL) {
            fr(0, *(void **)(data_0211dc5c.ctx + 0x1118), 0);
            *(void **)(data_0211dc5c.ctx + 0x1118) = NULL;
        }
        fr(0, data_0211dc5c.ctx, 0);
        data_0211dc5c.ctx = NULL;
    }
}

#pragma thumb reset
