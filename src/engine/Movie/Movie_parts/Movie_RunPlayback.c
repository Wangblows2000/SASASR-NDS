#include <nitro/types.h>
#include "base.h"
#ifdef PLATFORM_DC
#include "dc_movie.h"
#include "dc_vram.h"
#else
#define DC_VRAM_RANGE(addr, size) ((void *)(addr))
#endif

typedef struct CPContext CPContext;
typedef struct FSArchive FSArchive;
typedef struct FSArchiveInterface FSArchiveInterface;
typedef struct FSArchiveResource FSArchiveResource;
typedef struct FSArgReadFile FSArgReadFile;
typedef struct FSDateTime FSDateTime;
typedef struct FSDirEntry FSDirEntry;
typedef struct FSDirPos FSDirPos;
typedef struct FSDirectoryEntryInfo FSDirectoryEntryInfo;
typedef struct FSFile FSFile;
typedef struct FSFileID FSFileID;
typedef struct FSFindPathInfo FSFindPathInfo;
typedef struct FSGetPathInfo FSGetPathInfo;
typedef struct FSOpenFileDirectInfo FSOpenFileDirectInfo;
typedef struct FSOpenFileFastInfo FSOpenFileFastInfo;
typedef struct FSPathInfo FSPathInfo;
typedef struct FSROMFATArchiveContext FSROMFATArchiveContext;
typedef struct FSReadDirInfo FSReadDirInfo;
typedef struct FSReadFileInfo FSReadFileInfo;
typedef struct FSSeekDirInfo FSSeekDirInfo;
typedef struct OSAlarm OSAlarm;
typedef struct OSContext OSContext;
typedef struct OSMutex OSMutex;
typedef struct OSMutexLink OSMutexLink;
typedef struct OSMutexQueue OSMutexQueue;
typedef struct OSThread OSThread;
typedef struct OSThreadLink OSThreadLink;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct Pad Pad;
typedef struct Player_0203cb18 Player_0203cb18;
typedef struct ScreenFade ScreenFade;

typedef enum FSResult {
    FS_RESULT_SUCCESS = 0,
    FS_RESULT_FAILURE = 1,
    FS_RESULT_BUSY = 2,
    FS_RESULT_CANCELED = 3,
    FS_RESULT_UNSUPPORTED = 4,
    FS_RESULT_ERROR = 5,
    FS_RESULT_PROC_ASYNC = 256,
    FS_RESULT_PROC_DEFAULT = 257,
    FS_RESULT_PROC_UNKNOWN = 258
} FSResult;

typedef enum OSThreadState {
    OS_THREAD_STATE_WAITING = 0,
    OS_THREAD_STATE_READY = 1,
    OS_THREAD_STATE_TERMINATED = 2
} OSThreadState;

typedef s32 fx32;

struct FSFileID {
    /* 000 */ void *arc;
    /* 004 */ u32 file_id;
};

struct OSThreadQueue {
    /* 000 */ OSThread *head;  /* 4 */
    /* 004 */ OSThread *tail;
};

struct CPContext {
    /* 000 */ u64 div_numer;
    /* 008 */ u64 div_denom;
    /* 010 */ u64 sqrt;
    /* 018 */ u16 div_mode;
    /* 01a */ u16 sqrt_mode;
};

struct OSContext {
    /* 000 */ u32 cpsr;  /* 1f, or 3f for a thumb entry; OSi_ExitThread_ArgSpecified sets 80 (IRQ off) */
    /* 004 */ u32 r[13];  /* r0..r12; r[0] = thread argument */
    /* 038 */ u32 sp;
    /* 03c */ u32 lr;  /* OS_ExitThread for a new thread */
    /* 040 */ u32 pc_plus4;
    /* 044 */ u32 sp_svc;
    /* 048 */ CPContext cp_context;
};

struct OSThreadLink {
    /* 000 */ OSThread *prev;  /* 4 */
    /* 004 */ OSThread *next;
};

struct OSMutexQueue {
    /* 000 */ OSMutex *head;  /* 4 */
    /* 004 */ OSMutex *tail;
};

typedef void (*OSThreadDestructor)(void *arg);

struct OSThread {
    /* 000 */ OSContext context;
    /* 064 */ OSThreadState state;  /* u32; the ITCM IRQ code reads it as u16 */
    /* 068 */ OSThread *next;  /* list of all threads, sorted by priority */
    /* 06c */ u32 id;
    /* 070 */ u32 priority;  /* smaller = runs first */
    /* 074 */ void *profiler;  /* set to 0 only */
    /* 078 */ OSThreadQueue *queue;  /* queue it sleeps in */
    /* 07c */ OSThreadLink link;  /* links in that queue: prev 7c, next 80 */
    /* 084 */ OSMutex *mutex;  /* mutex it waits for in OS_LockMutex */
    /* 088 */ OSMutexQueue mutexQueue;  /* mutexes it owns */
    /* 090 */ u32 stackTop;  /* lowest address */
    /* 094 */ u32 stackBottom;  /* highest address */
    /* 098 */ u32 stackWarningOffset;  /* set to 0 only */
    /* 09c */ OSThreadQueue joinQueue;  /* threads in OS_JoinThread */
    /* 0a4 */ void *specific[3];  /* [0] is the CPSSoc of the NitroWiFi stack (seg49) */
    /* 0b0 */ OSAlarm *alarmForSleep;  /* alarm of OS_Sleep */
    /* 0b4 */ OSThreadDestructor destructor;
    /* 0b8 */ void *userParameter;  /* not used here */
    /* 0bc */ u32 systemErrno;  /* not used here */
};

struct OSMutexLink {
    /* 000 */ OSMutex *next;  /* 4 */
    /* 004 */ OSMutex *prev;
};

struct OSMutex {
    /* 000 */ OSThreadQueue queue;  /* threads waiting for it */
    /* 008 */ OSThread *thread;  /* owner, 0 = free */
    /* 00c */ u32 count : 24;  /* lock depth */
    /* 00c */ u32 type : 8;  /* OSMutexType >> 24, 0 while free */
    /* 010 */ OSMutexLink link;  /* in OSThread.mutexQueue: next 10, prev 14 */
};

struct FSROMFATArchiveContext {
    /* 000 */ u32 base;  /* 00 or an object pointer for custom read functions */
    /* 004 */ u32 fat;  /* offset, or address when the tables are loaded */
    /* 008 */ u32 fat_size;
    /* 00c */ u32 fnt;
    /* 010 */ u32 fnt_size;
    /* 014 */ u32 fat_bak;
    /* 018 */ u32 fnt_bak;
    /* 01c */ void *load_mem;  /* buffer of FS_LoadArchiveTables, 0 = not loaded */
    /* 020 */ FSResult (*read_func)(struct FSArchive *, void *dst, u32 pos, u32 size);
    /* 024 */ FSResult (*write_func)(struct FSArchive *, const void *src, u32 pos, u32 size);
    /* 028 */ u32 unk_28;  /* table_func in the older SDK; not used here */
    /* 02c */ FSResult (*proc)(struct FSFile *, u32 command);
    /* 030 */ u32 proc_flag;  /* bit n = ask proc first for command n */
};

struct FSArchive {
    /* 000 */ union { char ptr[4]; const char *longName; } name;  /* ptr[3] == 0: inline name, else pointer into 0212925c */
    /* 004 */ struct FSArchive *next;
    /* 008 */ struct FSFile *list;  /* queued commands, first one runs */
    /* 00c */ OSThreadQueue queue;  /* waits for SUSPENDING to end */
    /* 014 */ u32 flag;
    /* 018 */ u32 lastCommand;  /* last released command that was no event */
    /* 01c */ FSResult lastResult;
    /* 020 */ FSROMFATArchiveContext *userdata;  /* first argument of FS_MountArchive */
    /* 024 */ const FSArchiveInterface *vtbl;
    /* 028 */ FSROMFATArchiveContext context;
};

struct FSArchiveInterface {
    /* 000 */ FSResult (*readFile)(struct FSArchive *, struct FSFile *, void *dst, u32 *length);
    /* 004 */ FSResult (*writeFile)(struct FSArchive *, struct FSFile *, const void *src, u32 *length);
    /* 008 */ FSResult (*seekDirectory)(struct FSArchive *, struct FSFile *, u32 id, u32 position);
    /* 00c */ FSResult (*readDirectory)(struct FSArchive *, struct FSFile *, FSDirectoryEntryInfo *);
    /* 010 */ FSResult (*findPath)(struct FSArchive *, u32 baseid, const char *path, u32 *id, BOOL isDirectory);
    /* 014 */ FSResult (*getPath)(struct FSArchive *, struct FSFile *, BOOL isDirectory, char *buffer, u32 *length);  /* flag not used */
    /* 018 */ FSResult (*openFileFast)(struct FSArchive *, struct FSFile *, u32 id, u32 mode);
    /* 01c */ FSResult (*openFileDirect)(struct FSArchive *, struct FSFile *, u32 top, u32 bottom, u32 *id);
    /* 020 */ FSResult (*closeFile)(struct FSArchive *, struct FSFile *);
    /* 024 */ void (*activate)(struct FSArchive *);
    /* 028 */ void (*idle)(struct FSArchive *);
    /* 02c */ void (*suspend)(struct FSArchive *);
    /* 030 */ void (*resume)(struct FSArchive *);
    /* 034 */ FSResult (*openFile)(struct FSArchive *, struct FSFile *, u32 baseid, const char *path, u32 mode);
    /* 038 */ FSResult (*seekFile)(struct FSArchive *, struct FSFile *, s32 *offset, u32 origin);
    /* 03c */ FSResult (*getFileLength)(struct FSArchive *, struct FSFile *, u32 *length);
    /* 040 */ FSResult (*getFilePosition)(struct FSArchive *, struct FSFile *, u32 *position);
    /* 044 */ void (*mount)(struct FSArchive *);  /* 0 */
    /* 048 */ void (*unmount)(struct FSArchive *);
    /* 04c */ FSResult (*getArchiveCaps)(struct FSArchive *, u32 *caps);
    /* 050 */ void *createFile;  /* 54 58 0 */
    /* 054 */ void *deleteFile;
    /* 058 */ void *renameFile;
    /* 05c */ FSResult (*getPathInfo)(struct FSArchive *, u32 baseid, const char *path, FSPathInfo *);
    /* 060 */ void *setPathInfo;  /* 64 68 6c 0 */
    /* 064 */ void *createDirectory;
    /* 068 */ void *deleteDirectory;
    /* 06c */ void *renameDirectory;
    /* 070 */ FSResult (*getArchiveResource)(struct FSArchive *, FSArchiveResource *);
    /* 074 */ void *unk_74;  /* 78 7c 0 */
    /* 078 */ void *flushFile;
    /* 07c */ void *setFileLength;
    /* 080 */ FSResult (*openDirectory)(struct FSArchive *, struct FSFile *, u32 baseid, const char *path, u32 mode);
    /* 084 */ FSResult (*closeDirectory)(struct FSArchive *, struct FSFile *);
    /* 088 */ FSResult (*setSeekCache)(struct FSArchive *, struct FSFile *, void *buf, u32 size);  /* 0 */
};

struct FSArchiveResource {
    /* 000 */ u64 totalSize;  /* ROM size, header +80 */
    /* 008 */ u64 availableSize;  /* 0 */
    /* 010 */ u32 maxFileHandles;  /* 7fffffff; 10..1f are written as two s64 */
    /* 014 */ u32 currentFileHandles;  /* 0 */
    /* 018 */ u32 maxDirectoryHandles;  /* 7fffffff */
    /* 01c */ u32 currentDirectoryHandles;  /* 0 */
    /* 020 */ u32 unk_20[4];  /* 0; probably sector and cluster counts */
};

struct FSArgReadFile {
    /* 000 */ void *buffer;
    /* 004 */ u32 length;
};

struct FSDateTime {
    /* 000 */ u32 year;
    /* 004 */ u32 month;
    /* 008 */ u32 day;
    /* 00c */ u32 hour;
    /* 010 */ u32 minute;
    /* 014 */ u32 second;
};

struct FSDirPos {
    /* 000 */ struct FSArchive *arc;
    /* 004 */ u16 own_id;
    /* 006 */ u16 index;
    /* 008 */ u32 pos;
};

struct FSDirEntry {
    /* 000 */ union { FSFileID file_id; FSDirPos dir_id; } u;
    /* 00c */ BOOL is_directory;
    /* 010 */ u32 name_len;
    /* 014 */ char name [128];
};

struct FSDirectoryEntryInfo {
    /* 000 */ char shortname [16];  /* first 4 bytes cleared by 020cb520 (sizeof of the pointer) */
    /* 010 */ u32 shortname_length;  /* 0 */
    /* 014 */ char longname [0x104];
    /* 118 */ u32 longname_length;
    /* 11c */ u32 attributes;
    /* 120 */ FSDateTime unk_120;  /* access, change and creation time in some order; only 138 is written */
    /* 138 */ FSDateTime unk_138;
    /* 150 */ FSDateTime unk_150;
    /* 168 */ u32 filesize;
    /* 16c */ u32 id;  /* file id, or directory own_id | index << 16; -1 = none */
};

struct FSSeekDirInfo {
    /* 000 */ FSDirPos pos;
};

struct FSReadDirInfo {
    /* 000 */ FSDirEntry *p_entry;
    /* 004 */ BOOL skip_string;
};

struct FSFindPathInfo {
    /* 000 */ FSDirPos pos;
    /* 00c */ const char *path;
    /* 010 */ BOOL find_directory;
    /* 014 */ void *result;
};

struct FSGetPathInfo {
    /* 000 */ u8 *buf;
    /* 004 */ u32 buf_len;
    /* 008 */ u16 total_len;
    /* 00a */ u16 dir_id;
};

struct FSOpenFileFastInfo {
    /* 000 */ FSFileID id;
};

struct FSOpenFileDirectInfo {
    /* 000 */ u32 top;
    /* 004 */ u32 bottom;
    /* 008 */ u32 index;
};

struct FSReadFileInfo {
    /* 000 */ void *dst;
    /* 004 */ u32 len_org;
    /* 008 */ u32 len;
};

struct FSFile {
    /* 000 */ struct FSFile *next;  /* archive command list */
    /* 004 */ void *userdata;  /* &prop while open, 0 when closed */
    /* 008 */ FSArchive *arc;
    /* 00c */ u32 stat;
    /* 010 */ void *argument;  /* FSArg* of the running command */
    /* 014 */ FSResult error;
    /* 018 */ OSThreadQueue queue;
    /* 020 */ union { struct { u32 own_id; u32 top; u32 bottom; u32 pos; } file; struct { FSDirPos pos; u32 parent; } dir; } prop;
    /* 030 */ union { FSSeekDirInfo seekdir; FSReadDirInfo readdir; FSFindPathInfo findpath; FSGetPathInfo getpath; FSOpenFileFastInfo openfilefast; FSOpenFileDirectInfo openfiledirect; FSReadFileInfo readfile; FSArgReadFile asyncRead; } arg;
};

struct FSPathInfo {
    /* 000 */ u32 attributes;
    /* 004 */ FSDateTime times[3];  /* cleared */
    /* 04c */ u32 filesize;
    /* 050 */ u32 id;
};

struct Pad {
    /* 000 */ s32 a;
    /* 004 */ s32 b;
    /* 008 */ s32 r;
    /* 00c */ s32 l;
    /* 010 */ s32 start;
    /* 014 */ s32 select;
    /* 018 */ s32 x;
    /* 01c */ s32 y;
    /* 020 */ s32 debugButton;
    /* 024 */ s32 left;
    /* 028 */ s32 right;
    /* 02c */ s32 up;
    /* 030 */ s32 down;
    /* 034 */ u8 unk_34[4];
    /* 038 */ u8 touchEnabled;
    /* 039 */ u8 skipTouchInit;
    /* 03a */ u8 touchAvailable;
    /* 03b */ u8 pad_3b[0x1];
    /* 03c */ s32 touchX;  /* +3c -1 = not touched */
    /* 040 */ s32 touchY;
    /* 044 */ u8 isSampling;
    /* 045 */ u8 pad_45[0x3];
    /* 048 */ s32 frames;
    /* 04c */ u8 touchJustPressed;
    /* 04d */ u8 lidClosedOnline;  /* lid closed while a link is open */
    /* 04e */ u8 soundWasMuted;
    /* 04f */ u8 rumbleWasPaused;
    /* 050 */ u8 sleepDisabled;
};

struct ScreenFade {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ u8 suppress;  /* no brightness is written while set; every new fade clears it */
    /* 011 */ u8 isFading;
    /* 012 */ u8 enabled;
    /* 013 */ u8 useAlphaBlend;  /* set by the loading picture: blend BG and OBJ, leave master brightness at 0 */
    /* 014 */ u16 colour;  /* 0 = to black, all else to white */
    /* 016 */ u8 pad_16[0x2];
    /* 018 */ fx32 speed;  /* per step */
    /* 01c */ fx32 level;  /* 0 .. 1f.000 */
    /* 020 */ fx32 target;
};

struct Player_0203cb18 {
    u8 b0;
    u8 b1;
    u8 pad2[2];
    s16 *f4;
    u32 f8;
    vu32 fc;
    u32 f10;
    void *f14;
    vu32 f18;
    u32 f1c;
    u32 f20;
    volatile u64 f24;
    u64 f2c;
};

extern Player_0203cb18 sMovie;
extern u8 sMovieAlarm[];
extern Pad *gPad;
extern void *gDebugMenu;
extern ScreenFade *gScreenFade;

void FS_InitFile(FSFile *f);
BOOL FS_OpenFile(FSFile *f, const char *path);
void FS_CloseFile(FSFile *f);
void *Mods_Open(FSFile *f, s32 n);
u32 Mods_GetFrameCount(void *mv);
u32 Mods_GetSamplesPerBlock(void *mv);
u32 Mods_GetSampleRate(void *mv);
u32 Mods_GetFrameRate(void *mv);
BOOL Mods_NextFrame(void *mv);
void Mods_DecodeFrame(void *mv);
u32 Mods_GetAudioBlockCount(void *mv);
void Mods_DecodeAudioBlock(void *mv, s16 *buf);
void Mods_SkipFrame(void *mv);
void Mods_DrawFrame(void *mv, u32 vram, u32 a, u32 b);
void Mods_Close(void *mv);
void *_Znam(u32 size);
void _ZdaPv(void *p);
void memset(void *p, s32 v, u32 n);
void OS_CreateAlarm(void *alarm);
u64 OS_GetTick(void);
void OS_SetPeriodicAlarm(void *alarm, u64 start, u64 period, void (*cb)(void *), void *arg);
void OS_CancelAlarm(void *alarm);
void Movie_OnFrameTimer(void *arg);
void Movie_OnAudioBlockPlayed(void *arg);
void SND_StopTimer(s32 a, s32 b, s32 c, s32 d);
void SND_StartTimer(s32 a, s32 b, s32 c, s32 d);
void SND_UnlockChannel(s32 a, s32 b);
void SND_FlushCommand(s32 a);
void PM_GoSleepMode(s32 a, s32 b, s32 c);
void DC_StoreAll(void);
void DC_StoreRange(void *p, u32 n);
void SND_LockChannel(s32 a, s32 b);
void SND_SetupChannelPcm(s32 ch, s32 fmt, void *data, s32 loop, s32 loopStart, u32 loopLen, s32 vol, s32 shift, u32 timer, s32 pan);
void SND_SetupAlarm(s32 no, u32 tick, u32 period, void (*cb)(void *), void *arg);
u32 OS_GetConsoleType(void);
void Pad_UpdateTouch(Pad *g);
BOOL DebugMenu_IsOpen(void *p);
void DebugMenu_IsPadEnabled(void *p, s32 v);
void ScreenFade_FadeTo(ScreenFade *f, u32 col, s32 a, s32 b);
void BgScreen_UnloadVram(void *p);
void BgScreen_Unload(void *p);

#pragma thumb on

static inline u16 ReadKeys_0203cb18(void)
{
    u16 k = (u16)(((*(vu16 *)DSREG(0x04000130) | *(vu16 *)DSSHARED(0x02ffffa8)) ^ 0x2fff) & 0x2fff);
    return (u16)(k & ~((k & 0x40) << 1) & ~((k & 0x20) >> 1));
}

static inline BOOL Check_0203cb18(void)
{
    Pad *g = gPad;
    if (!DebugMenu_IsOpen(gDebugMenu)) {
        DebugMenu_IsPadEnabled(gDebugMenu, 0);
    } else {
        return FALSE;
    }
    return g->touchJustPressed;
}

#ifdef PLATFORM_DC

/* The player of the platform reads, shows and times the movie. What stays here is what the rest of
 * the game sees: the fades from and to white, and skipping with A or Start. The touch screen, which
 * also skipped, has no counterpart, so B does it as well: it is the A button of the Dreamcast. */
#define VBLANKS_PER_FRAME 4
#define DECODED_AHEAD 5     /* the fade counts decoded frames, which were this far ahead of the picture */

void GX_SetGraphicsMode(u32 mode, u32 bg, u32 dim);

void Movie_RunPlayback(const char *path)
{
    u16 prevKeys = ReadKeys_0203cb18();
    BOOL skipping = FALSE, ending = FALSE;
    s32 total = dc_movie_open(path);
    s32 frame;

    if (total == 0) {
        return;
    }
    /* video memory bank C, which here means: the 3D picture, no layers of the 2D engines */
    GX_SetGraphicsMode(2 | 2 << 2, 0, 0);
    ScreenFade_FadeTo(gScreenFade, 0x7fff, 0, 0x2000);
    sMovie.f8 = 0;
    while ((frame = dc_movie_frame()) >= 0) {
        u16 keys = ReadKeys_0203cb18();
        if (skipping) {
            if (--sMovie.f8 == 0) {
                break;
            }
        } else if (keys != prevKeys && (keys & (1 | 2 | 8)) && !gScreenFade->isFading) {
            skipping = TRUE;
            sMovie.f8 = 0x1e * VBLANKS_PER_FRAME;
            ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x1000);
        }
        prevKeys = keys;
        if (!ending && frame >= total - 0x1e - DECODED_AHEAD) {
            ending = TRUE;
            ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x1000);
        }
    }
    dc_movie_close();
}

#else

static inline BOOL SndOn_0203cb18(void)
{
    return (OS_GetConsoleType() & 0x40000000) || (OS_GetConsoleType() & 0x80000000);
}

static inline void Stop_0203cb18(void)
{
    SND_StopTimer(1, 0, 1, 0);
    SND_UnlockChannel(1, 0);
    SND_FlushCommand(1);
}

void Movie_RunPlayback(const char *path)
{
    FSFile file;
    u32 w;
    u8 started;
    u16 prevKeys;
    u8 skipping;
    void *mv;
    u32 decoded;
    u32 total;
    u32 spf;
    u8 waitFlag;
    u64 n;
    s32 j;
    u32 spf64;
    u32 spf2;
    s32 th;
    s32 frame;
    u32 q;
    u32 timer;
    u32 x;
    u16 keys;
    u32 i;

    started = 0;
    prevKeys = ReadKeys_0203cb18();
    skipping = 0;
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path)) {
        return;
    }
    mv = Mods_Open(&file, 6);
    if (mv == 0) {
        return;
    }
    decoded = 0;
    frame = 0;
    total = Mods_GetFrameCount(mv);
    spf = Mods_GetSamplesPerBlock(mv);
    {
        u64 rate = 0xffb0ffULL / (0xffb0ffULL / Mods_GetSampleRate(mv));
        q = (u32)((rate << 24) / ((u64)spf * Mods_GetFrameRate(mv)));
    }
    sMovie.f1c = 7 * (q + 1);
    sMovie.f4 = _Znam(sMovie.f1c * spf * 2);
    memset(sMovie.f4, 0, sMovie.f1c * spf * 2);
    sMovie.f20 = 0;
    sMovie.f2c = 0;
    sMovie.f10 = 0;
    sMovie.fc = 1;
    waitFlag = 0;
    sMovie.f8 = 0;
    OS_CreateAlarm(sMovieAlarm);
    {
        u64 tick = OS_GetTick();
        u32 period = (u32)((((1000000ULL << 24) / Mods_GetFrameRate(mv)) * 0x82eaULL >> 6) / 1000);
        OS_SetPeriodicAlarm(sMovieAlarm, tick + 5, period, Movie_OnFrameTimer, 0);
    }
    if (Mods_NextFrame(mv)) {
        spf64 = spf >> 6;
        spf2 = spf << 1;
        th = (q + 1) * 3;
        do {
            if ((*(vu16 *)DSSHARED(0x02ffffa8) & 0x8000) >> 15) {
                if (started) {
                    Stop_0203cb18();
                }
                PM_GoSleepMode(0xc, 0, 0);
                if (started) {
                    memset(sMovie.f4, 0, sMovie.f1c * spf * 2);
                    DC_StoreAll();
                    if (sMovie.f2c > sMovie.f24) {
                        sMovie.f2c -= sMovie.f24;
                    } else {
                        sMovie.f2c = 0;
                    }
                    sMovie.f24 = 0;
                    sMovie.f20 = (u32)sMovie.f2c * spf;
                    if (sMovie.f20 == sMovie.f1c * spf) {
                        sMovie.f20 = 0;
                    }
                    timer = 0xffb0ff / Mods_GetSampleRate(mv);
                    x = spf64 * (timer << 1);
                    DC_StoreRange(sMovie.f4, sMovie.f1c * spf * 2);
                    SND_LockChannel(1, 0);
                    SND_SetupChannelPcm(0, 1, sMovie.f4, 1, 0, (sMovie.f1c * spf) >> 1, 0x7f, 0, timer, 0x40);
                    SND_SetupAlarm(0, x, x, Movie_OnAudioBlockPlayed, 0);
                    SND_StartTimer(1, 0, 1, 0);
                    SND_FlushCommand(1);
                }
            }
            Mods_DecodeFrame(mv);
            decoded++;
            if (SndOn_0203cb18() && Mods_GetSampleRate(mv)) {
                n = Mods_GetAudioBlockCount(mv);
                j = 0;
                if (j < n) {
                    w = sMovie.f20;
                    do {
                        if (started) {
                            while ((u64)sMovie.f1c - (sMovie.f2c - sMovie.f24) == 0) {
                            }
                        }
                        Mods_DecodeAudioBlock(mv, sMovie.f4 + w);
                        DC_StoreRange(sMovie.f4 + sMovie.f20, spf2);
                        w = sMovie.f20 = sMovie.f20 + spf;
                        if (w == sMovie.f1c * spf) {
                            w = sMovie.f20 = 0;
                        }
                        (sMovie.f2c)++;
                        j++;
                    } while (j < n);
                }
                if (!started && decoded >= 6) {
                    timer = 0xffb0ff / Mods_GetSampleRate(mv);
                    x = spf64 * (timer << 1);
                    DC_StoreRange(sMovie.f4, sMovie.f1c * spf * 2);
                    started = 1;
                    SND_LockChannel(1, 0);
                    SND_SetupChannelPcm(0, 1, sMovie.f4, 1, 0, (sMovie.f1c * spf) >> 1, 0x7f, 0, timer, 0x40);
                    SND_SetupAlarm(0, x, x, Movie_OnAudioBlockPlayed, 0);
                    SND_StartTimer(1, 0, 1, 0);
                    SND_FlushCommand(1);
                }
            }
            if (decoded >= 6 || !Mods_GetSampleRate(mv)) {
                s32 diff = (s32)(sMovie.f2c - sMovie.f24);
                if (sMovie.b1 || (diff <= th && !waitFlag && Mods_GetSampleRate(mv))) {
                    Mods_SkipFrame(mv);
                    waitFlag = 1;
                } else {
                    while (sMovie.fc == 0) {
                    }
                    while (sMovie.f18 != 1) {
                    }
                    sMovie.f18 = 0;
                    Mods_DrawFrame(mv, (s32)DC_VRAM_RANGE(sMovie.f10 == 0 ? 0x06820000 : 0x06800000, 0x18000), 0x100, 0);
                    waitFlag = 0;
                    sMovie.fc = 0;
                }
            }
            keys = ReadKeys_0203cb18();
            Pad_UpdateTouch(gPad);
            if (keys != prevKeys || Check_0203cb18()) {
                prevKeys = keys;
                if (sMovie.b1 == 0 && ((keys & 1) || (keys & 8) || Check_0203cb18())) {
                    if (gScreenFade->isFading == 0 && !skipping) {
                        sMovie.f8 = 0x1e;
                        skipping = 1;
                        ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, skipping << 12);
                    }
                }
            }
            if (++frame == total) {
                break;
            }
            if (frame == 3) {
                ScreenFade_FadeTo(gScreenFade, 0x7fff, 0, 0x2000);
            }
            if (frame == total - 0x1e) {
                ScreenFade_FadeTo(gScreenFade, 0x7fff, 0x1f, 0x1000);
            }
            if (skipping) {
                if (sMovie.f8 == 0) {
                    break;
                }
                sMovie.f8--;
            }
        } while (Mods_NextFrame(mv));
    }
    if (!skipping) {
        for (i = 0; i < 5; i++) {
            while (sMovie.fc == 0) {
            }
            while (sMovie.f18 != 1) {
            }
            sMovie.f18 = 0;
            Mods_DrawFrame(mv, (s32)DC_VRAM_RANGE(sMovie.f10 == 0 ? 0x06820000 : 0x06800000, 0x18000), 0x100, 0);
            sMovie.fc = 0;
        }
    }
    if (SndOn_0203cb18() && started == 1) {
        Stop_0203cb18();
    }
    OS_CancelAlarm(sMovieAlarm);
    _ZdaPv(sMovie.f4);
    Mods_Close(mv);
    FS_CloseFile(&file);
    *(vu32 *)DSREG(0x04001000) &= 0xffffe0ff;
    if (sMovie.f14) {
        BgScreen_UnloadVram(sMovie.f14);
        BgScreen_Unload(sMovie.f14);
        sMovie.f14 = 0;
    }
}

#endif /* PLATFORM_DC */

#pragma thumb reset
