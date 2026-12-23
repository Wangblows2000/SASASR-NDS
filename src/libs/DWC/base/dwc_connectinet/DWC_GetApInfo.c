#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;        /* 0x00 */
    u32 f4;        /* 0x04 */
    u32 f8;        /* 0x08 */
    u8 fc[0xa];    /* 0x0c */
    u8 f16[0x21];  /* 0x16 */
    u8 f37[6];     /* 0x37 */
} UnkStruct_0206f814;

void MI_CpuFill8(void *p, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 DWC_GetInetStatus(void);
u32 DWC_AC_GetApType(void);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
u8 *WCM_GetApMacAddress(void);
u8 *WCM_GetApEssid(u16 *len);
void DC_InvalidateRange(void *p, u32 n);
BOOL DWC_AC_GetApSpotInfo(u8 *buf);
u32 DWC_AC_GetApWepMode(void);

BOOL DWC_GetApInfo(UnkStruct_0206f814 *p) {
    u8 buf[10];
    u16 len;
    BOOL ret = FALSE;
    u32 en;
    u8 *src;

    MI_CpuFill8(p, 0, 0x40);
    p->f4 = 0xff;
    if (DWC_GetInetStatus() != 4) {
        return ret;
    }
    p->f0 = DWC_AC_GetApType();
    if (p->f0 == 0xff || (s32)p->f0 > 0x63) {
        p->f0 = 0x63;
        return FALSE;
    }
    en = OS_DisableInterrupts();
    src = WCM_GetApMacAddress();
    DC_InvalidateRange(src, 6);
    if (src == NULL) {
        OS_RestoreInterrupts(en);
        return ret;
    }
    MI_CpuCopy8(src, p->f37, 6);
    if (p->f0 <= 2) {
        src = WCM_GetApEssid(&len);
        DC_InvalidateRange(src, 0x20);
        if (src == NULL) {
            OS_RestoreInterrupts(en);
            return ret;
        }
        MI_CpuCopy8(src, p->f16, len);
    }
    OS_RestoreInterrupts(en);
    if (DWC_AC_GetApSpotInfo(buf)) {
        s32 d = 0;
        u32 v;
        if (buf[0] >= '0' && buf[0] <= '9') {
            d = 1;
        }
        v = buf[0] - '0';
        if (d == 0) {
            v = 0xff;
        }
        p->f4 = v;
        MI_CpuCopy8(&buf[1], p->fc, 9);
    } else {
        p->f4 = 0xff;
    }
    p->f8 = DWC_AC_GetApWepMode();
    return TRUE;
}

#pragma thumb reset
