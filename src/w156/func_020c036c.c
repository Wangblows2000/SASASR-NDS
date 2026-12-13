#include <nitro/types.h>
#include "w42/fndlist.h"

extern s32 data_0212412c;
extern W42List data_02124130;

W42List *func_020c0350(W42HeapHead *h);

#pragma thumb on
void func_020c036c(W42HeapHead *h, u32 sig, u32 start, u32 end, u16 opt) {
    h->sig = sig;
    h->start = start;
    h->end = end;
    h->attr.word = 0;
    h->attr.word &= ~0xff;
    h->attr.word |= (u8)opt;
    func_020c01fc(&h->children, 4);
    if (data_0212412c == 0) {
        func_020c01fc(&data_02124130, 4);
        data_0212412c = 1;
    }
    func_020c0224(func_020c0350(h), h);
}
#pragma thumb reset
