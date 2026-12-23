#ifndef LIBS_RUNTIME_CPLUS_EXCEPTION_FRAME_H
#define LIBS_RUNTIME_CPLUS_EXCEPTION_FRAME_H

#include <nitro/types.h>
#include "base.h"

typedef struct CatchInfo CatchInfo;
typedef struct ExceptionContext ExceptionContext;

typedef void (*ExcDtor)(void *object, s32 mode);

struct CatchInfo {
    /* 000 */ void *object;
    /* 004 */ const char *type;
    /* 008 */ ExcDtor dtor;
    /* 00c */ void *part;  /* caught base part, or &pointer for a thrown pointer */
    /* 010 */ void *pointer;  /* adjusted copy of a thrown pointer (type starts with '*') */
    /* 014 */ u32 unk_14;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char __exception_table_end__[];
extern char __exception_table_start__[];
extern const char *object[6];

u32 Exception_PopStackFrame(ExceptionContext *ctx);
void Exception_ReadFrameInfo(ExceptionContext *ctx, ExceptionContext *info);
BOOL __FindExceptionTable(ExceptionContext *info, u32 pc);
const u8 *Exception_SkipFrameInfo(const u8 *p);
void Exception_JumpToHandler(void *ctx, void *info, u32 addr);
void __rethrow(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_RUNTIME_CPLUS_EXCEPTION_FRAME_H */
