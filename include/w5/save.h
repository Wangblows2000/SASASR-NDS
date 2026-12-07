#ifndef W5_SAVE_H
#define W5_SAVE_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    s32 result;
    u32 pad4;
    void *obj;         /* 0x08 */
    u32 padc;
    u8 data10[0x48];
    u8 pad58[0x1410 - 0x58];
    u8 flag;           /* 0x1410 */
    u8 pad1411;
    u8 dirty;          /* 0x1412 */
    u8 pad1413;
    u32 arg;           /* 0x1414 */
    u32 slots[3];      /* 0x1418 */
    u32 slots2[0x18];  /* 0x1424 */
    u8 cur;            /* 0x1484 */
    u8 cur2;           /* 0x1485 */
} UnkStruct_Save;
extern void *data_021145d4;
BOOL func_020060c0(void *p);
BOOL func_020060d4(void *p);
BOOL func_0200610c(void *p);
BOOL func_0200640c(void *p);
BOOL func_02006570(void *p);
int func_02006620(void *p, u32 a);
BOOL func_02006724(void *p, u32 a);
BOOL func_020067c8(void *p);
BOOL func_02006868(void *p, u32 a);
BOOL func_020069b0(void *p);
void func_020d5174(void *p, int v, u32 n);
#ifdef __cplusplus
}
#endif
#endif
