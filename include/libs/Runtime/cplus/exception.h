#ifndef LIBS_RUNTIME_CPLUS_EXCEPTION_H
#define LIBS_RUNTIME_CPLUS_EXCEPTION_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/Runtime/cplus/exception_frame.h"

typedef struct AngleConstants AngleConstants;
typedef struct ArrayCookie ArrayCookie;
typedef struct CatchBlock CatchBlock;
typedef struct CatchInfo CatchInfo;
typedef struct ChannelDsConstants ChannelDsConstants;
typedef struct ExcContext ExcContext;
typedef struct ExcInfo ExcInfo;
typedef struct ExceptionContext ExceptionContext;
typedef struct ExceptionIndexEntry ExceptionIndexEntry;
typedef struct ExceptionInfo ExceptionInfo;
typedef struct ExceptionSpecification ExceptionSpecification;
typedef struct NameHash NameHash;
typedef struct SounderGroupStatics SounderGroupStatics;
typedef struct SounderStatics SounderStatics;
typedef struct UnkCtx_020e97bc UnkCtx_020e97bc;
typedef struct UnkStruct_020e9f6c_A UnkStruct_020e9f6c_A;
typedef struct UnkStruct_020e9f6c_B UnkStruct_020e9f6c_B;
typedef struct UnkStruct_020ea0a8_A UnkStruct_020ea0a8_A;
typedef struct UnkStruct_020ea0a8_B UnkStruct_020ea0a8_B;

struct AngleConstants {
    /* 000 */ u8 pad_0[0x3244];
    /* 3244 */ fx32 pi;  /* from the float 3.14159 */
    /* 3248 */ fx32 degToRad;  /* pi * two / fullCircle, set at start-up */
};

struct ArrayCookie {
    /* 000 */ u32 elementSize;
    /* 004 */ u32 count;
};

struct CatchBlock {
    /* 000 */ s32 partOffset;  /* from __throw_catch_compare */
    /* 004 */ const char *type;  /* 0 = catch (...) */
    /* 008 */ u32 handlerOffset;  /* from functionStart */
    /* 00c */ s32 catchInfoOffset;  /* from frame */
};

struct ChannelDsConstants {
    /* 000 */ s32 unk_00;
    /* 004 */ s32 unk_04;
    /* 008 */ fx32 one;  /* added to the value of channel+60 in 0205a500 */
    /* 00c */ fx32 degToRad;
    /* 010 */ fx32 fullCircle;
    /* 014 */ fx32 two;
    /* 018 */ fx32 pi;
};

struct ExceptionContext {
    /* 000 */ const char *throwType;  /* type string, 0 = rethrow */
    /* 004 */ void *object;  /* thrown object */
    /* 008 */ ExcDtor dtor;  /* its destructor or 0 */
    /* 00c */ struct CatchInfo *active;  /* catch info of the active catch block (rethrow only) */
    /* 010 */ u32 returnAddress;  /* code address looked up in the tables */
    /* 014 */ u32 sp;
    /* 018 */ u32 frame;  /* base of all frame offsets: sp, r7 or r11 */
    /* 01c */ u32 regs[16];
    /* 05c */ u32 throwSp;  /* sp at the throw */
    /* 060 */ u32 frameSize;
    /* 064 */ u32 argSize;  /* only with hasFramePointer */
    /* 068 */ u16 savedRegs;  /* mask r4..r11 and lr (4000) */
    /* 06a */ u8 hasExtraSave;  /* record flag 20, 0x10 more bytes of saved area */
    /* 06b */ u8 hasFramePointer;  /* record flag 40 */
    /* 06c */ u8 usesR7;  /* record flag 80: frame pointer r7 (Thumb), otherwise r11 */
};

struct ExceptionIndexEntry {
    /* 000 */ u32 start;
    /* 004 */ u32 size;  /* bit 0: the record is stored in the data word itself */
    /* 008 */ u32 data;  /* address of the record, or the record */
};

struct ExceptionInfo {
    /* 000 */ u32 functionStart;
    /* 004 */ const u8 *record;  /* 0 = function without a record */
    /* 008 */ const u8 *action;  /* current action, 0 = none */
    /* 00c */ struct ExceptionIndexEntry *tableStart;
    /* 010 */ struct ExceptionIndexEntry *tableEnd;
    /* 014 */ u32 unk_14;  /* copied, never read here */
};

struct ExceptionSpecification {
    /* 000 */ u32 count;
    /* 004 */ u32 handlerOffset;
    /* 008 */ s32 catchInfoOffset;
    /* 00c */ const u8 *types;  /* count unaligned type string addresses */
};

struct SounderGroupStatics {
    /* 000 */ fx32 pi;
    /* 004 */ s32 unk_04;  /* cd */
    /* 008 */ fx32 unk_08;  /* 100.0, divisor in 0205d940 */
    /* 00c */ s32 unk_0c;
    /* 010 */ s32 min;  /* 0, lower limit in 0205d940 */
    /* 014 */ fx32 max;  /* 100.0, upper limit in 0205d940 */
    /* 018 */ NameHash typeId;
    /* 01c */ const char *className;
    /* 020 */ fx32 unk_20;  /* 1.0 */
    /* 024 */ s32 unk_24;
    /* 028 */ s32 unk_28;
    /* 02c */ s32 unk_2c;
    /* 030 */ fx32 degToRad;
    /* 034 */ fx32 fullCircle;
    /* 038 */ fx32 two;
};

struct SounderStatics {
    /* 000 */ fx32 pi;
    /* 004 */ const char *className;
    /* 008 */ NameHash typeId;  /* copied to iSAL2_Sounder+28 */
    /* 00c */ fx32 degToRad;
    /* 010 */ fx32 fullCircle;
    /* 014 */ fx32 two;
};

struct UnkStruct_020e9f6c_A {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u32 f10;
    u32 f14;
};

struct UnkStruct_020e9f6c_B {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 *fc;
    u32 f10;
    u32 f14;
    u8 *f18;
    struct { u32 w[21]; } regs;
};

struct UnkStruct_020ea0a8_A {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u32 f10;
    u32 f14;
};

struct UnkStruct_020ea0a8_B {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    struct { u32 w[21]; } regs;
};

struct UnkCtx_020e97bc {
    u8 pad0[4];
    u32 state;
    const u8 *action;
    u8 pad1[0xc];
    u8 sub[1];
};

/* Unwinder context of the CodeWarrior ARM C++ exception runtime
 * (filled by __rethrow, walked by Exception_HandleThrow). */
struct ExcContext {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 retAddr;   /* 0x10 */
    u32 sp;        /* 0x14 */
    u32 frame;     /* 0x18 */
    u32 regs[16];  /* 0x1c */
    u32 savedSp;   /* 0x5c */
    u32 frameSize; /* 0x60 */
    u32 argSize;   /* 0x64 */
    u16 regMask;   /* 0x68 */
    u8 hasFrame;   /* 0x6a */
    u8 hasArgs;    /* 0x6b */
    u8 useR7;      /* 0x6c */
};

/* Exception-table lookup result (see Exception_FindRecord). */
struct ExcInfo {
    u32 start;
    u32 info;
    u32 action;
    u32 tabStart;
    u32 tabEnd;
    u32 unk14;
};

#ifdef __cplusplus
extern "C" {
#endif

const u8 *Exception_DecodeSigned(const u8 *p, s32 *out);
const u8 *Exception_DecodeUnsigned(const u8 *p, u32 *out);
ExceptionIndexEntry *Exception_FindIndexEntry(ExceptionIndexEntry *tab, int count, u32 addr);
void Exception_FindRecord(u32 pc, ExceptionContext *ctx);
s32 Exception_CurrentAction(u8 *p0);
u8 Exception_NextAction(UnkCtx_020e97bc *ctx);
void Exception_UnwindStack(ExcContext *ctx, ExcInfo *info, const u8 *target);
u32 *Exception_FindActiveCatch(UnkStruct_020e9f6c_B *out, UnkStruct_020e9f6c_A *in);
BOOL Exception_IsInSpecification(u32 a, ExceptionSpecification *s);
void Exception_HandleUnexpected(ExceptionContext *ctx, ExceptionContext *info, ExceptionSpecification *spec, const u8 *p);
u8 *Exception_FindCatchBlock(UnkStruct_020ea0a8_B *out, UnkStruct_020ea0a8_A *in, void *act);
void Exception_InitCatchInfo(u8 *p0, s32 p1, s32 p2);
void Exception_HandleThrow(ExceptionContext *ctx);
void __end__catch(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_RUNTIME_CPLUS_EXCEPTION_H */
