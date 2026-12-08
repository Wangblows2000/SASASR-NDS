#ifndef W27_H
#define W27_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 f0;          /* 0x00 */
    u8 done;        /* 0x01 */
    u8 pad2[2];
    void *f4;       /* 0x04 */
    union {
        u32 w;
        struct {
            u32 lo : 4;
            u32 hi : 28;
        } b;
    } f8;           /* 0x08 */
    void (*cb)(void); /* 0x0c */
} UnkStruct_0212028c;
extern UnkStruct_0212028c data_0212028c;

#ifdef __cplusplus
}
#endif
#endif
