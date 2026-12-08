#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 year; u32 month; u32 day; u32 week; } UnkStruct_RTCDate;
typedef struct { u32 hour; u32 minute; u32 second; } UnkStruct_RTCTime;
void func_020d8a80(UnkStruct_RTCDate *d);
void func_020d8af0(UnkStruct_RTCTime *t);
u32 func_020d8f7c(UnkStruct_RTCDate *d, UnkStruct_RTCTime *t);

u32 func_020bca4c(void) {
    UnkStruct_RTCDate date;
    UnkStruct_RTCTime time;
    func_020d8a80(&date);
    func_020d8af0(&time);
    return func_020d8f7c(&date, &time) + 0x386d4380;
}

#pragma thumb reset
