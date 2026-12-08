#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 w[4]; } UnkHdr_0208eeb0;
typedef struct UnkStruct_0208eeb0 {
    UnkHdr_0208eeb0 hdr;
    u32 unk10;
    u32 unk14;
    struct UnkStruct_0208eeb0 *next;
} UnkStruct_0208eeb0;
void *func_020758c0(u32, u32);
extern UnkStruct_0208eeb0 *data_0212040c;

UnkStruct_0208eeb0 *func_0208eeb0(UnkHdr_0208eeb0 *src) {
    UnkStruct_0208eeb0 *p = func_020758c0(4, 0x1c);
    if (p == 0) {
        return 0;
    }
    p->hdr = *src;
    p->next = 0;
    p->unk10 = 0;
    if (data_0212040c == 0) {
        data_0212040c = p;
        return p;
    } else {
        p->next = data_0212040c;
        data_0212040c = p;
        return p;
    }
}

#pragma thumb reset
