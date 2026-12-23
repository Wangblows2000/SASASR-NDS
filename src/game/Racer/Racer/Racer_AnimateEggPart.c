#include <nitro/types.h>

typedef struct { u32 v; } Hash_0202be68;

typedef struct {
    u8 pad0[0x900];
    fx32 f900;
} UnkStruct_0202be68;

extern u32 sEggPartHashGuard;
extern Hash_0202be68 sEggPartHash;
extern char data_0210678c[];
u32 NameHash_FromString(Hash_0202be68 *h, const char *s);

#pragma thumb on

void Racer_AnimateEggPart(UnkStruct_0202be68 *p, Hash_0202be68 h, s32 a2, s32 a3, u16 *out)
{
    if (!(sEggPartHashGuard & 1)) {
        sEggPartHash.v = NameHash_FromString(&sEggPartHash, data_0210678c);
        sEggPartHashGuard |= 1;
    }
    if (h.v == sEggPartHash.v)
        *out += (u16)(((s64)p->f900 * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
}

#pragma thumb reset
