#include <nitro/types.h>
#include "w63/ctx450.h"

#pragma thumb on

BOOL func_020751bc(UnkSub_w63_02120450 *s);
void func_02075024(void *id, u32 a, char *out);
u64 func_02074d34(void *p);
BOOL func_020751a8(UnkId_w63 *id);
BOOL func_02075158(UnkId_w63 *id);
void func_020750dc(UnkId_w63 *id);
u64 func_020d7dd8(void);
void func_02074d7c(UnkId_w63 *id, u32 v);
void func_02071adc(u32 a, char *s, u64 v, void *fn1, void *fn2);
void *func_020758c0(u32 heap, u32 size);
void func_020758ec(u32 heap, void *p, u32 a);

void func_02090bd8(void) {
    u64 v;

    if (func_020751bc(data_02120450->f1c)) {
        func_02075024(data_02120450->f1c->f10, data_02120450->f1c->f24, data_02120450->f248);
        v = func_02074d34(data_02120450->f1c->f10);
    } else {
        if (!func_020751a8(&data_02120450->f3c)) {
            if (func_02075158(&data_02120450->f1c->f4)) {
                data_02120450->f3c = data_02120450->f1c->f4;
            } else {
                func_020750dc(&data_02120450->f3c);
            }
        } else {
            func_02074d7c(&data_02120450->f3c, (u32)((func_020d7dd8() * 0x5d588b656c078965ULL + 0x269ec3) >> 32));
        }
        func_02075024(&data_02120450->f3c, data_02120450->fc, data_02120450->f248);
        v = 0;
    }
    func_02071adc(data_02120450->f10, data_02120450->f251, v, func_020758c0, func_020758ec);
}

#pragma thumb reset
