#include <nitro/types.h>

#pragma thumb on

typedef u32 (*UnkFree_020c6348)(u32 key);

extern UnkFree_020c6348 data_021139a0;
extern UnkFree_020c6348 data_021139a8;

void *func_020c6524(void *res);
void *func_020c652c(void *res);
void func_020c5ed0(void *mdlSet);
u32 func_020c5aa8(void *tex);
void func_020c5a34(void *tex, u32 *key0, u32 *key1);

void func_020c6348(u32 *res) {
    switch (*res) {
    case 0x30415642:
        break;
    case 0x30414d42:
        break;
    case 0x30414342:
        break;
    case 0x30415442:
        break;
    case 0x30505442:
        break;
    case 0x30444d42: {
        void *mdlSet = func_020c6524(res);
        if (func_020c652c(res) != NULL) {
            func_020c5ed0(mdlSet);
        }
    }
    case 0x30585442: {
        void *tex = func_020c652c(res);
        if (tex != NULL) {
            u32 key0;
            u32 key1;
            u32 plttKey = func_020c5aa8(tex);
            func_020c5a34(tex, &key0, &key1);
            if (plttKey != 0) {
                data_021139a8(plttKey);
            }
            if (key1 != 0) {
                data_021139a0(key1);
            }
            if (key0 != 0) {
                data_021139a0(key0);
            }
        }
        break;
    }
    }
}

#pragma thumb reset
