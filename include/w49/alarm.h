#ifndef W49_ALARM_H
#define W49_ALARM_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*W49AlarmHandler)(void *arg);
typedef struct W49Alarm {
    W49AlarmHandler handler; /* 0x00 */
    void *arg;               /* 0x04 */
    u32 tag;                 /* 0x08 */
    u64 fire;                /* 0x0c */
    struct W49Alarm *prev;   /* 0x14 */
    struct W49Alarm *next;   /* 0x18 */
    u64 period;              /* 0x1c */
    u64 start;               /* 0x24 */
} W49Alarm;

typedef struct {
    u32 f0;            /* 0x00 */
    W49Alarm *head;    /* 0x04 */
    W49Alarm *tail;    /* 0x08 */
} W49AlarmQueue;
extern W49AlarmQueue data_02129a58;

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d86f4(void);
u64 func_020d7dd8(void);
void func_020d7ef8(W49Alarm *alarm, u64 fire);
void func_020d7e5c(W49Alarm *alarm);
#ifdef __cplusplus
}
#endif
#endif
