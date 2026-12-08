#include <nitro/types.h>
#include <w46/cardrom.h>

#pragma thumb on

void func_020c9f64(u32 src);
void func_020d64c0(u32 mask);
void func_020d64e4(u32 mask);
u32 func_020c9f90(void);
void func_020ca55c(void);

void func_020ca17c(void) {
    UnkRomReq_020ca17c *req = data_02128f80.req;
    if (req != 0) {
        req->src += 0x200;
        req->dst += 0x200;
        if ((req->len -= 0x200) != 0) {
            func_020c9f64(req->src);
            return;
        }
        data_02128e40.dma->stop(data_02128e40.dmaCh);
        func_020d64c0(0x80000);
        func_020d64e4(0x80000);
        data_02128f80.req = 0;
        func_020c9f90();
        func_020ca55c();
        if (req->cb != 0) {
            req->cb(req->arg);
        }
    }
}

#pragma thumb reset
