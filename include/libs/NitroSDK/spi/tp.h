#ifndef LIBS_NITROSDK_SPI_TP_H
#define LIBS_NITROSDK_SPI_TP_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSystem/snd/sndarc_loader.h"

typedef struct PMSleepCallbackInfo PMSleepCallbackInfo;
typedef struct PMWork PMWork;
typedef struct SNDDrumSet SNDDrumSet;
typedef struct SNDInstData SNDInstData;
typedef struct SNDKeySplit SNDKeySplit;
typedef union SPITpData SPITpData;
typedef struct TPCalibrateParam TPCalibrateParam;
typedef struct TPData TPData;
typedef struct TPWork TPWork;

#define SND_PXI_TAG                7
#define SND_PLAYER_OFS_PRIORITY    0x04  /* u8 */
#define SND_PLAYER_OFS_VOLUME      0x06  /* s16, external fader */
#define SND_PLAYER_OFS_TEMPO_RATIO 0x1a  /* u16 */
#define SND_TRACK_OFS_PITCH        0x0c  /* s16, external pitch */
#define TP_PXI_TAG                 6
#define TP_VALIDITY_VALID          0
#define TP_VALIDITY_INVALID_X      1
#define TP_VALIDITY_INVALID_Y      2
#define TP_VALIDITY_INVALID_XY     3
#define TP_REQUEST_COMMAND_FLAG_SAMPLING 1  /* 1 << command, for busy and error flags and TP_WaitBusy / CheckBusy / CheckError */
#define TP_REQUEST_COMMAND_FLAG_AUTO_ON  2
#define TP_REQUEST_COMMAND_FLAG_AUTO_OFF 4
#define PM_PXI_TAG                 8
#define PM_WAIT_CYCLES_LCD         0x360000  /* wait before the LCD or the power is switched */
#define PM_WAIT_CYCLES_RETRY       0x51d23   /* wait between two tries of a command */
#define PM_INVALID_COMMAND         0xffff
#define PM_LED_PATTERN_WIRELESS    15        /* highest pattern the ARM7 accepts; seg38 0208e20c sets it */
#define PM_TRIGGER_KEY             0x01      /* wake up conditions of PM_GoSleepMode */
#define PM_TRIGGER_RTC_ALARM       0x02
#define PM_TRIGGER_COVER_OPEN      0x04
#define PM_TRIGGER_CARD            0x08      /* removed for a multiboot game; if it fires, the console powers off */
#define PM_TRIGGER_CARTRIDGE       0x10      /* removed if no option cartridge is present */
#define PM_TRIGGER_BACKLIGHT_TOP   0x40      /* internal: top backlight was on */
#define PM_TRIGGER_BACKLIGHT_BOTTOM 0x80     /* internal: bottom backlight was on */
#define PM_WAIT_IN_IRQ_MODE        2     /* CPU is in IRQ mode */
#define PM_WAIT_IRQ_DISABLED       4     /* I bit of the CPSR is set */
#define PM_WAIT_IME_OFF            8     /* IME is 0 */

typedef enum SNDCommandID {
    SND_COMMAND_STOP_SEQ = 1,
    SND_COMMAND_PREPARE_SEQ = 2,
    SND_COMMAND_START_PREPARED_SEQ = 3,
    SND_COMMAND_PLAYER_PARAM = 6,
    SND_COMMAND_TRACK_PARAM = 7,
    SND_COMMAND_ALLOCATABLE_CHANNEL = 9,
    SND_COMMAND_START_TIMER = 12,
    SND_COMMAND_STOP_TIMER = 13,
    SND_COMMAND_SETUP_CHANNEL_PCM = 14,
    SND_COMMAND_SETUP_ALARM = 18,
    SND_COMMAND_CHANNEL_TIMER = 19,
    SND_COMMAND_CHANNEL_VOLUME = 20,
    SND_COMMAND_CHANNEL_PAN = 21,
    SND_COMMAND_OUTPUT_SELECTOR = 25,
    SND_COMMAND_LOCK_CHANNEL = 26,
    SND_COMMAND_UNLOCK_CHANNEL = 27,
    SND_COMMAND_SHARED_WORK = 29,
    SND_COMMAND_INVALIDATE_SEQ = 30,
    SND_COMMAND_INVALIDATE_BANK = 31,
    SND_COMMAND_INVALIDATE_WAVE = 32
} SNDCommandID;

typedef enum SNDInstType {
    SND_INST_PCM = 1,
    SND_INST_PSG = 2,
    SND_INST_NOISE = 3,
    SND_INST_DIRECTPCM = 4,
    SND_INST_NULL = 5,
    SND_INST_DRUM_SET = 16,
    SND_INST_KEY_SPLIT = 17
} SNDInstType;

typedef enum TPRequestCommand {
    TP_REQUEST_COMMAND_SAMPLING = 0,
    TP_REQUEST_COMMAND_AUTO_ON = 1,
    TP_REQUEST_COMMAND_AUTO_OFF = 2,
    TP_REQUEST_COMMAND_AUTO_SAMPLING = 16
} TPRequestCommand;

typedef enum TPRequestResult {
    TP_RESULT_SUCCESS = 0,
    TP_RESULT_INVALID_PARAMETER = 1,
    TP_RESULT_ILLEGAL_STATUS = 2,
    TP_RESULT_EXCLUSIVE = 3,
    TP_RESULT_PXI_BUSY = 4
} TPRequestResult;

typedef enum TPState {
    TP_STATE_READY = 0,
    TP_STATE_AUTO_SAMPLING = 2
} TPState;

typedef enum PMResult {
    PM_RESULT_SUCCESS = 0,
    PM_RESULT_BUSY = 1,
    PM_RESULT_ERROR = 2
} PMResult;

typedef enum PMLEDStatus {
    PM_LED_ON = 1,
    PM_LED_BLINK_LOW = 2,
    PM_LED_BLINK_HIGH = 3
} PMLEDStatus;

typedef enum PMLCDTarget {
    PM_LCD_TOP = 0,
    PM_LCD_BOTTOM = 1,
    PM_LCD_ALL = 2
} PMLCDTarget;

typedef enum PMSwitch {
    PM_OFF = 0,
    PM_ON = 1
} PMSwitch;

typedef enum PMPxiCommand {
    PM_PXI_SLEEP_START = 96,
    PM_PXI_UTILITY = 97,
    PM_PXI_SLEEP_END = 98,
    PM_PXI_WAKE_UP = 99
} PMPxiCommand;

typedef enum PMUtility {
    PM_UTIL_LED_ON = 1,
    PM_UTIL_LED_BLINK_HIGH = 2,
    PM_UTIL_LED_BLINK_LOW = 3,
    PM_UTIL_LCD_BOTTOM_BACKLIGHT_ON = 4,
    PM_UTIL_LCD_BOTTOM_BACKLIGHT_OFF = 5,
    PM_UTIL_LCD_TOP_BACKLIGHT_ON = 6,
    PM_UTIL_LCD_TOP_BACKLIGHT_OFF = 7,
    PM_UTIL_LCD_ALL_BACKLIGHT_ON = 8,
    PM_UTIL_LCD_ALL_BACKLIGHT_OFF = 9,
    PM_UTIL_SOUND_POWER_ON = 10,
    PM_UTIL_SOUND_POWER_OFF = 11,
    PM_UTIL_FORCE_POWER_OFF = 14,
    PM_UTIL_GET_STATUS = 15,
    PM_UTIL_SET_AMP = 16,
    PM_UTIL_SET_AMP_GAIN = 17,
    PM_UTIL_SET_LED_PATTERN = 18
} PMUtility;

struct TPData {
    /* 000 */ u16 x;  /* raw 0..4095 or screen 0..255 */
    /* 002 */ u16 y;  /* raw 0..4095 or screen 0..191 */
    /* 004 */ u16 touch;  /* 0 off, 1 on */
    /* 006 */ u16 validity;  /* TP_VALIDITY_ */
};

typedef void (*PMCallback)(u32 result, void *arg);

struct PMWork {
    /* 000 */ u16 initialized;
    /* 002 */ u16 pad_2;
    /* 004 */ u32 lcdOffCount;  /* V-blank count when the LCD was turned off; on again only after 7 more ("offTime") */
    /* 008 */ u32 dispOffCount;  /* V-blank count of the last GX_DispOff; LCD off waits 2 frames if it is recent (the present header calls it "onTime", which is wrong) */
    /* 00c */ volatile u32 isSleepEnd;  /* set by PXI command 63, ends the halt loop of PM_GoSleepMode */
    /* 010 */ PMSleepCallbackInfo *preSleepList;  /* symbol data_0212b6f0 */
    /* 014 */ u32 ampState;  /* sent when the LCD is turned on; nobody writes it, so always 0 */
    /* 018 */ PMSleepCallbackInfo *postSleepList;  /* symbol data_0212b6f8 */
    /* 01c */ u32 dmaControl[4];  /* DMAxCNT before the sleep; written, never read. Symbol data_0212b6fc */
    /* 02c */ volatile u32 isLocked;  /* a command is in progress. Symbol data_0212b70c */
    /* 030 */ PMCallback callback;
    /* 034 */ void *callbackArg;
    /* 038 */ u16 *returnValue;  /* gets the 8 bit reply of PM_PXI_UTILITY, may be NULL */
};

struct SNDDrumSet {
    /* 000 */ u8 min;
    /* 001 */ u8 max;
    /* 002 */ SNDInstData instOffset[1];
};

struct SNDKeySplit {
    /* 000 */ u8 key[8];
    /* 008 */ SNDInstData instOffset[1];
};

union SPITpData {
    /* 000 */ u16 halfs[2];
    /* 000 */ struct { u32 x : 12; u32 y : 12; u32 touch : 1; u32 validity : 2; u32 : 5; } e;
};

struct TPCalibrateParam {
    /* 000 */ s16 x0;  /* raw x of screen x 0, times 4 */
    /* 002 */ s16 y0;
    /* 004 */ s16 xDotSize;  /* raw units per pixel, times 256 */
    /* 006 */ s16 yDotSize;
};

typedef void (*TPRecvCallback)(TPRequestCommand command, TPRequestResult result, u16 index);

struct TPWork {
    /* 000 */ u16 initialized;
    /* 002 */ u16 pad_2;
    /* 004 */ TPRecvCallback callback;  /* always NULL in this ROM (only TP_Init writes it) */
    /* 008 */ TPData buffer;  /* last single sample */
    /* 010 */ u16 index;  /* newest entry of samplingBufs */
    /* 012 */ u16 frequency;  /* auto samples per frame */
    /* 014 */ TPData *samplingBufs;
    /* 018 */ u16 bufSize;  /* entries of samplingBufs */
    /* 01a */ u16 pad_1a;
    /* 01c */ struct { s32 x0; s32 xDotSize; s32 xDotInv; s32 y0; s32 yDotSize; s32 yDotInv; } calibrateParam;
    /* 034 */ u16 isCalibrated;  /* 0: TP_GetCalibratedPoint copies the raw sample */
    /* 036 */ u16 state;  /* TPState */
    /* 038 */ volatile u16 errorFlags;  /* 1 << command */
    /* 03a */ volatile u16 busyFlags;  /* 1 << command; must be read as volatile in the wait loops */
};

#ifdef __cplusplus
extern "C" {
#endif

extern TPWork sWork_tp;

void TPi_TpCallback(u32 tag, u32 data, BOOL err);
void TP_Init(void);
BOOL TP_GetUserInfo(TPCalibrateParam *p);
void TP_SetCalibrateParam(const TPCalibrateParam *p);
void TP_RequestSamplingAsync(void);
s32 TP_GetCalibratedResult(u8 *p0);
void TP_RequestAutoSamplingStartAsync(u16 vcount, u16 freq, TPData *buf, u16 n);
void TP_RequestAutoSamplingStopAsync(void);
s32 TP_GetLatestIndexInAuto(void);
u32 TP_CalcCalibrateParam(TPCalibrateParam *cal, u16 rx1, u16 ry1, u16 dx1, u16 dy1, u16 rx2, u16 ry2, u16 dx2, u16 dy2);
void TP_GetCalibratedPoint(TPData *dst, const TPData *src);
void TP_WaitBusy(u32 mask);
void TP_WaitAllBusy(void);
s32 TP_CheckBusy(s32 p0);
s32 TP_CheckError(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_NITROSDK_SPI_TP_H */
