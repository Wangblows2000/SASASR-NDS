#ifndef W188_PM_H
#define W188_PM_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* power-manager state at data_0212b6e0 */
typedef struct {
    u16 init;                                         /* 0x00 */
    u16 _02;
    u32 offTime;                                      /* 0x04 */
    u32 onTime;                                       /* 0x08 */
    u32 flagC;                                        /* 0x0c */
    u8 _10[0x2c - 0x10];
    u32 busy;                                         /* 0x2c */
    void (*cb)(s32 result, void *arg, void *st, u32); /* 0x30 */
    void *cbArg;                                      /* 0x34 */
    u16 *data;                                        /* 0x38 */
} W188PmState;

extern W188PmState data_0212b6e0;

#ifdef __cplusplus
}
#endif
#endif
