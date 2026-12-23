#ifndef LIBS_RUNTIME_CPLUS_EXCEPTION_SUPPORT_H
#define LIBS_RUNTIME_CPLUS_EXCEPTION_SUPPORT_H

#include <nitro/types.h>
#include "base.h"

typedef struct ExceptionHandlers ExceptionHandlers;

typedef enum ExceptionAction {
    EXC_ACTION_END = 0,
    EXC_ACTION_BRANCH = 1,
    EXC_ACTION_DESTROY_LOCAL = 2,
    EXC_ACTION_DESTROY_LOCAL_COND = 3,
    EXC_ACTION_DESTROY_POINTER = 4,
    EXC_ACTION_DESTROY_LOCAL_ARRAY = 5,
    EXC_ACTION_DESTROY_BASE = 6,
    EXC_ACTION_DESTROY_MEMBER = 7,
    EXC_ACTION_DESTROY_MEMBER_COND = 8,
    EXC_ACTION_DESTROY_MEMBER_ARRAY = 9,
    EXC_ACTION_DELETE_POINTER = 10,
    EXC_ACTION_DELETE_POINTER_COND = 11,
    EXC_ACTION_CATCH_BLOCK = 12,
    EXC_ACTION_ACTIVE_CATCH_BLOCK = 13,
    EXC_ACTION_TERMINATE = 14,
    EXC_ACTION_SPECIFICATION = 15,
    EXC_ACTION_CALL_WITH_ADDRESS = 16,
    EXC_ACTION_CALL_WITH_POINTER = 17,
    EXC_ACTION_DESTROY_VLA = 18,
    EXC_ACTION_SKIP = 19
} ExceptionAction;

struct ExceptionHandlers {
    /* 000 */ void (*terminate)(void);  /* dthandler */
    /* 004 */ void (*unexpected)(void);  /* duhandler */
};

typedef void (*ArrCtor)(void *);

#ifdef __cplusplus
extern "C" {
#endif

extern u8 thandler[];

void dthandler(void);
void duhandler(void);
void __register_global_object(s32 p0, s32 p1, u8 *p2);
int __throw_catch_compare(const u8 *thrown, const u8 *caught, s32 *offset);
void vec_DestroyRange(char *block, char *end, u32 size, void (*dtor)(void *));
void *__cxa_vec_new(u32 n, u32 size, u32 header, ArrCtor ctor, ArrCtor dtor);
void __cxa_vec_ctor(char *block, u32 n, u32 size, ArrCtor ctor, ArrCtor dtor);
void __cxa_vec_cleanup(char *block, u32 n, u32 size, ArrCtor dtor);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_RUNTIME_CPLUS_EXCEPTION_SUPPORT_H */
