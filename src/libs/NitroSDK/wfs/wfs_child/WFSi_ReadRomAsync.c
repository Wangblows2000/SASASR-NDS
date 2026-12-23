#include <nitro/types.h>

typedef struct UnkStruct_020ddb68 {
    u8 pad000[0xc];
    u32 active : 1; /* 0x00c */
    u32 rest : 31;
    u8 pad010[0xa60 - 0x10];
    u32 fa60;       /* 0xa60 */
    u32 fa64;       /* 0xa64 */
    u32 fa68;       /* 0xa68 */
    u32 fa6c;       /* 0xa6c */
    u32 fa70;       /* 0xa70 */
} UnkStruct_020ddb68;

void WFSi_ReallocBitmap(UnkStruct_020ddb68 *p, s32 n);
void WFSi_ReadSequence(UnkStruct_020ddb68 *p, u32 a);

#pragma thumb on

void WFSi_ReadRomAsync(UnkStruct_020ddb68 *p, u32 a, u32 b, u32 c, u32 d, u32 e) {
    if (p->active) {
        p->fa68 = a;
        p->fa60 = b;
        p->fa64 = c;
        p->fa6c = d;
        p->fa70 = e;
        WFSi_ReallocBitmap(p, c);
        WFSi_ReadSequence(p, 0);
    }
}

#pragma thumb reset
