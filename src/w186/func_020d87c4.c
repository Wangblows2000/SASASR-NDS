#include <nitro/types.h>

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);

typedef struct {
    u8 pad[0x388];
    u32 ready[2];
} UnkStruct_02fffc00;

extern u16 data_02129a9c;
extern PxiCb data_02129aa0[32];
u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d64e4(u32 mask);
void func_020d6360(u32 mask, void (*fn)(void));
void func_020d649c(u32 mask);
void func_020d8944(void);

static inline s32 GetRemote(void) { return *(vu16 *)0x04000180 & 0xf; }

#pragma thumb on
void func_020d87c4(void) {
    UnkStruct_02fffc00 *w = (UnkStruct_02fffc00 *)0x02fffc00;
    u32 e = func_020d83fc();
    if (data_02129a9c == 0) {
        s32 i;
        data_02129a9c = 1;
        w->ready[0] = 0;
        for (i = 0; i < 32; i++) {
            data_02129aa0[i] = 0;
        }
        *(vu16 *)0x04000184 = 0xc408;
        func_020d64e4(0x40000);
        func_020d6360(0x40000, func_020d8944);
        func_020d649c(0x40000);
        for (i = 0; ; i++) {
            s32 remote = GetRemote();
            s32 timeout;
            *(vu16 *)0x04000180 = remote << 8;
            if (remote == 0 && i > 4) {
                break;
            }
            for (timeout = 1000; (*(vu16 *)0x04000180 & 0xf) == remote; timeout--) {
                if (timeout <= 0) {
                    i = 0;
                    break;
                }
            }
        }
    }
    func_020d8410(e);
}
#pragma thumb reset
