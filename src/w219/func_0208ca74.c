#include <nitro/types.h>
#pragma thumb on
typedef struct { u16 count; u16 pad2; u32 offset; } UnkEnt_0208ca74;
extern UnkEnt_0208ca74 *data_02120394[];
extern void func_020d5074(u16 v, void *dst, u32 size);
extern void func_020d5058(const void *src, void *dst, u32 size);
extern void func_020d5088(const void *src, void *dst, u32 size);
void func_0208ca74(s32 set, s32 idx, u8 *dst) {
    u8 buf[8];
    UnkEnt_0208ca74 *bank = data_02120394[set];
    u8 *src = (u8 *)bank + bank[idx].offset;
    s32 count = bank[idx].count;
    s32 i;
    func_020d5074(0, buf, 8);
    for (i = 0; i < count; i++, src += 6, dst += 8) {
        func_020d5058(src, buf, 6);
        func_020d5088(buf, dst, 8);
    }
}
#pragma thumb reset
