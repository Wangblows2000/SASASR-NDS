#ifndef LIBS_NITROSDK_OS_OS_ALLOC_H
#define LIBS_NITROSDK_OS_OS_ALLOC_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/rtc/convert.h"
#include "libs/NitroSDK/rtc/external.h"

typedef struct Cell Cell;
typedef struct HeapDesc HeapDesc;
typedef struct NVRAMConfig NVRAMConfig;
typedef struct OSAlarm OSAlarm;
typedef struct OSBirthday OSBirthday;
typedef struct OSBootInfo OSBootInfo;
typedef struct OSContext OSContext;
typedef struct OSHeapInfo OSHeapInfo;
typedef struct OSSystemWork OSSystemWork;
typedef struct OSiAlarmQueue OSiAlarmQueue;
typedef struct OSiExContext OSiExContext;
typedef struct OSiExitCallback OSiExitCallback;
typedef struct OSiTickStatics OSiTickStatics;
typedef struct OSiVAlarmQueue OSiVAlarmQueue;
typedef union PXIFifoMessage PXIFifoMessage;
typedef struct RTCAlarmParam RTCAlarmParam;
typedef struct RTCRawAlarm RTCRawAlarm;
typedef union RTCRawData RTCRawData;
typedef struct RTCRawDate RTCRawDate;
typedef struct RTCRawStatus2 RTCRawStatus2;
typedef struct RTCRawTime RTCRawTime;
typedef struct RTCTime RTCTime;
typedef struct RTCWork RTCWork;
typedef struct W49HeapInfo W49HeapInfo;

#define HEADERSIZE 0x20
#define MINOBJSIZE 0x40           /* a smaller rest is not split off */
#define HW_C6_PR_4KB  0x16
#define HW_C6_PR_4MB  0x2a        /* used by the arena set-up for region 1 */
#define HW_C6_PR_ENABLE 1
#define HW_EXCP_VECTOR_MAIN DSSHARED(0x02fffd9c)   /* also written through the mirror 027ffd9c */
#define HW_LCD_LINES 0x107        /* 263 scan lines per frame */
#define OS_IE_V_COUNT        (1 << 2)
#define OS_IE_TIMER0         (1 << 3)
#define OS_IE_TIMER1         (1 << 4)
#define OS_IE_FIFO_RECV      (1 << 18)
#define OSi_VRAM_BANK_MASK 0x1ff
#define RTC_ALARM_ENABLE_WEEK   1
#define RTC_ALARM_ENABLE_HOUR   2
#define RTC_ALARM_ENABLE_MINUTE 4

typedef enum OSProcMode {
    OS_PROCMODE_USER = 16,
    OS_PROCMODE_FIQ = 17,
    OS_PROCMODE_IRQ = 18,
    OS_PROCMODE_SVC = 19,
    OS_PROCMODE_ABORT = 23,
    OS_PROCMODE_UNDEF = 27,
    OS_PROCMODE_SYS = 31
} OSProcMode;

typedef enum OSBootType {
    OS_BOOTTYPE_ROM = 1,
    OS_BOOTTYPE_DOWNLOAD_MB = 2
} OSBootType;

typedef enum OSEventMode {
    OS_EVENT_MODE_AND = 0,
    OS_EVENT_MODE_OR = 1
} OSEventMode;

typedef enum PXIProc {
    PXI_PROC_ARM9 = 0,
    PXI_PROC_ARM7 = 1
} PXIProc;

typedef enum PXIFifoTag {
    PXI_FIFO_TAG_EX = 0,
    PXI_FIFO_TAG_USER_0 = 1,
    PXI_FIFO_TAG_USER_1 = 2,
    PXI_FIFO_TAG_SYSTEM = 3,
    PXI_FIFO_TAG_NVRAM = 4,
    PXI_FIFO_TAG_RTC = 5,
    PXI_FIFO_TAG_TOUCHPANEL = 6,
    PXI_FIFO_TAG_SOUND = 7,
    PXI_FIFO_TAG_PM = 8,
    PXI_FIFO_TAG_MIC = 9,
    PXI_FIFO_TAG_WM = 10,
    PXI_FIFO_TAG_FS = 11,
    PXI_FIFO_TAG_CTRDG = 13,
    PXI_FIFO_TAG_CARD = 14,
    PXI_FIFO_TAG_WVR = 15,
    PXI_FIFO_TAG_CTRDG_Ex = 16,
    PXI_MAX_FIFO_TAG = 32
} PXIFifoTag;

typedef enum PXIFifoStatus {
    PXI_FIFO_SUCCESS = 0,
    PXI_FIFO_FAIL_SEND_ERR = -1,
    PXI_FIFO_FAIL_SEND_FULL = -2,
    PXI_FIFO_FAIL_RECV_ERR = -3,
    PXI_FIFO_FAIL_RECV_EMPTY = -4,
    PXI_FIFO_NO_CALLBACK_ENTRY = -5
} PXIFifoStatus;

typedef enum RTCAlarmStatus {
    RTC_ALARM_STATUS_OFF = 0,
    RTC_ALARM_STATUS_ON = 1
} RTCAlarmStatus;

typedef enum RTCResult {
    RTC_RESULT_SUCCESS = 0,
    RTC_RESULT_BUSY = 1,
    RTC_RESULT_ILLEGAL_PARAMETER = 2,
    RTC_RESULT_SEND_ERROR = 3,
    RTC_RESULT_INVALID_COMMAND = 4,
    RTC_RESULT_ILLEGAL_STATUS = 5,
    RTC_RESULT_FATAL_ERROR = 6
} RTCResult;

typedef enum RTCRequest {
    RTC_REQUEST_GET_DATE = 0,
    RTC_REQUEST_GET_TIME = 1,
    RTC_REQUEST_GET_DATETIME = 2,
    RTC_REQUEST_GET_ALARM1_STATUS = 6,
    RTC_REQUEST_GET_ALARM2_STATUS = 7,
    RTC_REQUEST_GET_ALARM_PARAM = 8,
    RTC_REQUEST_SET_ALARM1_STATUS = 9,
    RTC_REQUEST_SET_ALARM2_STATUS = 10
} RTCRequest;

typedef enum RTCPxiCommand {
    RTC_PXI_COMMAND_READ_DATETIME = 16,
    RTC_PXI_COMMAND_READ_DATE = 17,
    RTC_PXI_COMMAND_READ_TIME = 18,
    RTC_PXI_COMMAND_WRITE_STATUS2 = 39,
    RTC_PXI_COMMAND_INTERRUPT = 48
} RTCPxiCommand;

struct Cell {
    /* 000 */ Cell *prev;
    /* 004 */ Cell *next;
    /* 008 */ s32 size;  /* with header, multiple of 20h */
    /* 00c */ u8 pad_c[0x14];  /* header is rounded up to 20h; not part of the SDK struct */
};

struct HeapDesc {
    /* 000 */ s32 size;  /* below 0 = descriptor is free */
    /* 004 */ Cell *free;
    /* 008 */ Cell *allocated;
};

struct OSBirthday {
    /* 000 */ u8 month;
    /* 001 */ u8 day;
};

struct OSBootInfo {
    /* 000 */ u16 boot_type;  /* OSBootType */
    /* 002 */ u8 unk_2[0x3e];  /* the area up to 02fffc80 is 40h bytes; see the MB code in seg57 */
};

typedef s32 OSHeapHandle;

struct OSHeapInfo {
    /* 000 */ volatile OSHeapHandle currentHeap;  /* 1 after OS_InitAlloc */
    /* 004 */ s32 numHeaps;
    /* 008 */ void *arenaStart;  /* rounded up to 20h */
    /* 00c */ void *arenaEnd;  /* rounded down to 20h */
    /* 010 */ HeapDesc *heapArray;
};

struct OSSystemWork {
    /* 000 */ u8 unk_0[0x20];
    /* 020 */ u32 resetParameter;  /* argument of OS_ResetSystem */
    /* 024 */ u8 unk_24[0x18];
    /* 03c */ u32 vblankCount;
    /* 040 */ OSBootInfo bootInfo;
    /* 080 */ NVRAMConfig nvramUserInfo;
    /* 0f4 */ u8 macAddress[6];  /* OS_GetMacAddress */
    /* 0fa */ u8 unk_fa[0xa2];
    /* 19c */ void *exceptionVector;  /* 02fffd9c */
    /* 1a0 */ void *arenaLo[OS_ARENA_MAX];
    /* 1c4 */ void *arenaHi[OS_ARENA_MAX];
    /* 1e8 */ u32 realTimeClock[2];  /* raw RTC registers written by the ARM7, RTCRawData */
    /* 1f0 */ u8 unk_1f0[0x198];
    /* 388 */ u32 pxiHandleChecker[2];  /* bit per PXI tag with a callback, by PXIProc */
    /* 390 */ u32 micLastAddress;
    /* 394 */ u16 micSamplingData;
    /* 396 */ u16 unk_396;
    /* 398 */ u16 wmRssiPool;  /* random source of the wireless receiver */
    /* 39a */ u8 unk_39a[0xe];
    /* 3a8 */ u16 buttonXY;  /* 02ffffa8: X, Y, debug and lid bits from the ARM7 */
    /* 3aa */ u16 touchPanel[2];  /* raw sample; read as two halfwords for entropy */
    /* 3ae */ u8 unk_3ae[0x52];
};

struct OSiAlarmQueue {
    /* 000 */ OSAlarm *head;
    /* 004 */ OSAlarm *tail;
};

struct OSiExContext {
    /* 000 */ OSContext context;
    /* 064 */ u32 cp15;
    /* 068 */ u32 spsr;  /* not written by OSi_SetExContext in this build */
    /* 06c */ u32 exinfo;  /* bit 0 of the exception stack pointer */
};

struct OSiExitCallback {
    /* 000 */ void (*callback)(void *arg);  /* cleared before the call, never set in this ROM */
    /* 004 */ void *arg;
};

struct OSiTickStatics {
    /* 000 */ u16 OSi_UseTick;
    /* 002 */ u16 pad_2;
    /* 004 */ BOOL OSi_NeedResetTimer;  /* restart timer 0 at the next overflow; only cleared in this ROM */
    /* 008 */ vu64 OSi_TickCounter;  /* overflows of timer 0 = tick >> 16, 02129a50 */
};

struct OSiVAlarmQueue {
    /* 000 */ OSVAlarm *head;
    /* 004 */ OSVAlarm *tail;
};

union PXIFifoMessage {
    /* 000 */ struct { u32 tag : 5; u32 err : 1; u32 data : 26; } e;
    /* 000 */ u32 raw;
};

struct RTCAlarmParam {
    /* 000 */ RTCWeek week;
    /* 004 */ u32 hour;
    /* 008 */ u32 minute;
    /* 00c */ u32 enable;  /* RTC_ALARM_ENABLE_ */
};

union RTCRawData {
    /* 000 */ struct { RTCRawDate date; RTCRawTime time; } t;
    /* 000 */ struct { u16 status1; RTCRawStatus2 status2; RTCRawAlarm alarm; } a;
};

struct RTCTime {
    /* 000 */ u32 hour;
    /* 004 */ u32 minute;
    /* 008 */ u32 second;
};

typedef void (*RTCCallback)(RTCResult result, void *arg);

typedef void (*RTCInterrupt)(void);

struct RTCWork {
    /* 000 */ u32 lock;  /* 1 while a request runs */
    /* 004 */ RTCCallback callback;
    /* 008 */ void *buffer;  /* RTCDate, RTCTime, status or alarm parameter of the caller */
    /* 00c */ void *buffer2;  /* RTCTime of RTC_GetDateTime */
    /* 010 */ void *arg;
    /* 014 */ u32 request;  /* RTCRequest */
    /* 018 */ u32 step;  /* not 0 while a request needs another message */
    /* 01c */ RTCInterrupt interrupt;  /* ARM7 command 30 (alarm interrupt); never set in this ROM */
    /* 020 */ u32 syncResult;  /* result of the waiting functions */
};

typedef void (*OSiSetProtectionRegionFunc)(u32 param);

typedef u32 (*OSiGetProtectionRegionFunc)(void);

typedef void (*OSExceptionHandler)(u32 context, void *arg);

typedef void (*PXIFifoCallback)(PXIFifoTag tag, u32 data, BOOL err);

struct W49HeapInfo {
    s32 currentHeap;     /* 0x00 */
    s32 numHeaps;        /* 0x04 */
    void *arenaStart;    /* 0x08 */
    void *arenaEnd;      /* 0x0c */
    HeapDesc *heapArray; /* 0x10 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern OSHeapInfo *OSiHeapInfo[];

s32 DLAddFront(u8 *p0, u8 *p1);
s32 DLExtract(s32 p0, u8 *p1);
void *OS_AllocFromHeap(u32 id, s32 heap, s32 size);
s32 OS_SetCurrentHeap(s32 p0, s32 p1);
void *OS_InitAlloc(u32 id, W49HeapInfo *info, void *hi, s32 maxHeaps);
s32 OS_CreateHeap(u32 id, void *start, void *end);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_OS_OS_ALLOC_H */
