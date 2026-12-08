#include <nitro/types.h>
#include <w46/cardrom.h>

#pragma thumb on

u32 func_020d83fc(void);
void func_020d8410(u32 old);
void func_020c9f64(u32 src);
void func_020d6360(u32 mask, void (*fn)(void));
void func_020d64e4(u32 mask);
void func_020d649c(u32 mask);
void func_020ca17c(void);

void func_020ca1e0(UnkRomReq_020ca17c *req) {
    u32 en = func_020d83fc();
    data_02128f80.req = req;
    func_020d6360(0x80000, func_020ca17c);
    func_020d64e4(0x80000);
    func_020d649c(0x80000);
    func_020d8410(en);
    data_02128e40.dma->copy(data_02128e40.dmaCh, 0x04100010, req->dst, 0x200);
    func_020c9f64(req->src);
}

#pragma thumb reset
