#ifndef ENGINE_RESOURCE_FILE_H
#define ENGINE_RESOURCE_FILE_H

#include <nitro/types.h>
#include "base.h"

typedef struct FILE FILE;
typedef struct Obj_02005374 Obj_02005374;
typedef struct Obj_0200551c Obj_0200551c;
typedef struct Obj_02005668 Obj_02005668;
typedef struct SpeechQueueEntry SpeechQueueEntry;
typedef struct UnkStruct_02005334 UnkStruct_02005334;
typedef struct UnkStruct_02005468 UnkStruct_02005468;
typedef struct UnkStruct_02005620 UnkStruct_02005620;
typedef struct VIBiPulseEdgeContext VIBiPulseEdgeContext;
typedef struct __InStrCtrl __InStrCtrl;
typedef struct __file_modes __file_modes;
typedef struct __file_state __file_state;
typedef struct _loc_coll_cmpt _loc_coll_cmpt;
typedef struct _loc_ctype_cmpt _loc_ctype_cmpt;
typedef struct _loc_time_cmpt _loc_time_cmpt;
typedef struct lconv_part lconv_part;
typedef struct scan_format scan_format;

#define EDOM   0x21
#define ERANGE 0x22
#define EFPOS  0x28

typedef enum __critical_regions {
    atexit_funcs_access = 0,
    malloc_pool_access = 1,
    files_access = 2,
    console_status_access = 3,
    stderr_access = 4,
    other_files_access = 5,
    signal_funcs_access = 7
} __critical_regions;

struct SpeechQueueEntry {
    /* 000 */ void *archive;
    /* 004 */ s32 fileId;  /* 1 = none */
};

struct __file_modes {
    /* 000 */ unsigned int open_mode : 2;  /* bits 0-1 */
    /* 000 */ unsigned int io_mode : 3;  /* bits 2-4; UnkStruct_020e0f34 calls it "kind", UnkStream_* "mOpen" */
    /* 000 */ unsigned int buffer_mode : 2;  /* bits 5-6 */
    /* 000 */ unsigned int file_kind : 3;  /* bits 7-9; UnkStruct_020e0f34 calls it "mode" */
    /* 000 */ unsigned int file_orientation : 2;  /* bits 10-11 */
    /* 000 */ unsigned int binary_io : 1;  /* bit 12: no newline conversion */
};

struct __file_state {
    /* 000 */ unsigned int io_state : 3;
    /* 000 */ unsigned int free_buffer : 1;  /* fclose returns -1 when it is set */
    /* 004 */ unsigned char eof;
    /* 005 */ unsigned char error;
};

typedef int (*__pos_proc)(u32 handle, u32 *position, int whence, void *refCon);

typedef int (*__io_proc)(u32 handle, unsigned char *buf, u32 *count, void *refCon);

typedef int (*__close_proc)(u32 handle);

struct FILE {
    /* 000 */ u32 handle;  /* 0, 1, 2 */
    /* 004 */ __file_modes mode;  /* start values 124h, 128h, 108h: console; read / write / write; line, line, no buffer */
    /* 008 */ __file_state state;  /* +c eof, +d error */
    /* 010 */ u8 char_buffer;  /* start of the buffer when none is given (from the public header, no user here) */
    /* 011 */ u8 char_buffer_overflow;
    /* 012 */ u8 ungetc_buffer[2];  /* index io_state - 3 */
    /* 014 */ u16 ungetwc_buffer[2];  /* index io_state - 3, wide streams */
    /* 018 */ u32 position;  /* of the end of the loaded data */
    /* 01c */ u8 *buffer;
    /* 020 */ u32 buffer_size;  /* 0x100 */
    /* 024 */ u8 *buffer_ptr;
    /* 028 */ u32 buffer_len;  /* left in the buffer */
    /* 02c */ u32 buffer_alignment;  /* mask */
    /* 030 */ u32 saved_buffer_len;  /* buffer_len before ungetc */
    /* 034 */ u32 buffer_pos;  /* file position of buffer[0] */
    /* 038 */ __pos_proc position_proc;  /* NULL for the console */
    /* 03c */ __io_proc read_proc;  /* 020e95c4 */
    /* 040 */ __io_proc write_proc;  /* 020e95f4 */
    /* 044 */ __close_proc close_proc;  /* 020e9620 */
    /* 048 */ void *ref_con;
};

struct VIBiPulseEdgeContext {
    /* 000 */ u32 current_pos;  /* 0 at the start */
    /* 004 */ u32 pos_max;  /* pulse_num * 2 - 1 */
    /* 008 */ u32 rest_tick;  /* ticks = time * (33514 / 64) / 10 - 19 */
    /* 00c */ u32 on_tick[6];  /* symbol data_0212c48c */
    /* 024 */ u32 off_tick[6];  /* symbol data_0212c4a4 */
    /* 03c */ BOOL enable;  /* 1 = running */
    /* 040 */ u32 repeat_num;
    /* 044 */ u32 current_count;  /* 0 at the start */
    /* 048 */ void (*pulledOutCallback)(void);  /* user callback, never set in this ROM */
};

struct __InStrCtrl {
    /* 000 */ const char *NextChar;
    /* 004 */ int NullCharDetected;
};

struct _loc_coll_cmpt {
    /* 000 */ int char_start_value;
    /* 004 */ int char_coll_tab_size;
    /* 008 */ int unk_8;
    /* 00c */ const u16 *char_coll_table;
};

struct _loc_ctype_cmpt {
    /* 000 */ int (*decode)(wchar_t *, const char *, size_t);
    /* 004 */ int (*encode)(char *, wchar_t);
};

struct _loc_time_cmpt {
    /* 000 */ const char *am_pm;
    /* 004 */ const char *DateTime_Format;
    /* 008 */ const char *Twelve_hr_format;
    /* 00c */ const char *Date_Format;
    /* 010 */ const char *Time_Format;
    /* 014 */ const char *Day_Names;
    /* 018 */ const char *MonthNames;
    /* 01c */ const char *TimeZone;
};

struct lconv_part {
    /* 000 */ struct _loc_time_cmpt *time;
    /* 004 */ struct _loc_coll_cmpt *coll;
    /* 008 */ struct _loc_ctype_cmpt *ctype;
};

struct scan_format {
    /* 000 */ u8 suppress_assignment;
    /* 001 */ u8 field_width_specified;
    /* 002 */ u8 argument_options;
    /* 003 */ u8 conversion_char;  /* FFh = bad conversion */
    /* 004 */ int field_width;
    /* 008 */ u8 char_set[32];  /* one bit per character for %s and %[ */
};

struct UnkStruct_02005620 {
    u8 unk0[0xc];
    union {
        void *ptr;
        u8 flag;
    } unkC;
};

struct Obj_02005668 {
    s32 len;
    u8 *data;
    s32 size;
    union {
        u8 *buf;
        u8 flag;
    } u;
    SpeechQueueEntry path;
    s32 pos;
};

struct Obj_02005374 {
    s32 len;
    u8 pad4[8];
    union {
        u8 *buf;
        u8 flag;
    } u;
    s32 f10;
    s32 f14;
    s32 f18;
};

struct UnkStruct_02005468 {
    s32 size;
    u8 unk4[8];
    union {
        u8 *buf;
        u8 flag;
    } unkC;
    SpeechQueueEntry fileId;
    s32 pos;
};

struct Obj_0200551c {
    s32 len;
    u8 pad4[8];
    union {
        u8 *buf;
        u8 flag;
    } u;
    SpeechQueueEntry path;
    s32 pos;
};

struct UnkStruct_02005334 {
    u32 unk0;
    void *unk4;
    u32 unk8;
    union {
        void *ptr;
        u8 flag;
    } unkC;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sFileSystem[];

void FileSystem_Init(void);
BOOL FileSystem_Exists(const char *path);
void *FileReader_ctor(u8 *p0);
UnkStruct_02005334 *FileReader_dtor(UnkStruct_02005334 *self);
BOOL FileReader_Open(Obj_02005374 *o, SpeechQueueEntry *path);
s32 FileReader_Read(UnkStruct_02005468 *self, void *dst, s32 len);
s32 FileReader_ReadCompressed(Obj_0200551c *o, void *dst, s32 n);
void FileReader_Close(UnkStruct_02005620 *self);
void FileReader_FreeData(u8 *p0);
BOOL FileReader_LoadById(Obj_02005668 *o, SpeechQueueEntry *path, BOOL term, BOOL comp);
u32 FileReader_LoadByPath(void *self, const char *path, u32 a, u32 b);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_RESOURCE_FILE_H */
