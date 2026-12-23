#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

W68Ctx *WCMi_GetSystemWork(void);
void MI_CpuFill8(void *p, int v, int n);
void MI_CpuCopy8(const void *src, void *dst, int n);
void WCM_UpdateOption(void *cb);
int WcmWmConnect(void);

int WCM_ConnectAsync(u16 *cfg, W68Key *key, void *cb) {
    int en = OS_DisableInterrupts();
    W68Ctx *c = WCMi_GetSystemWork();
    int r;
    if (c == 0) {
        OS_RestoreInterrupts(en);
        return 1;
    }
    switch (c->state) {
    case 3:
        if (cfg == 0) {
            OS_RestoreInterrupts(en);
            return 1;
        }
        if (cfg[0x3c / 2] != 0) {
            OS_RestoreInterrupts(en);
            return 1;
        }
        if (key != 0) {
            if ((key->type <= 3 && key->len >= 4) || c->keylen > 0x40) {
                OS_RestoreInterrupts(en);
                return 1;
            }
            c->keytype = key->type;
            if (key->type == 0) {
                MI_CpuFill8(c->key, 0, 0x50);
            } else if (key->type <= 3) {
                c->keylen = key->len;
                MI_CpuCopy8(key->data, c->key, 0x50);
            } else {
                c->keylen = key->len;
                MI_CpuCopy8(key->data, c->key, c->keylen);
            }
        } else {
            MI_CpuFill8(c->key, 0, 0x54);
        }
        MI_CpuCopy8(cfg, c->f12e0, 0xc0);
        WCM_UpdateOption(cb);
        break;
    case 8:
        OS_RestoreInterrupts(en);
        return 2;
    case 9:
        OS_RestoreInterrupts(en);
        return 0;
    default:
        OS_RestoreInterrupts(en);
        return 1;
    }
    if (c->f12df == 1) {
        r = WcmWmConnect();
    } else {
        r = 7;
    }
    OS_RestoreInterrupts(en);
    return r;
}

#pragma thumb reset
