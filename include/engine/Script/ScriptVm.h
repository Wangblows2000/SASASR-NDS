#ifndef ENGINE_SCRIPT_SCRIPTVM_H
#define ENGINE_SCRIPT_SCRIPTVM_H

#include <nitro/types.h>
#include "base.h"

typedef struct ScriptArray ScriptArray;
typedef struct ScriptArrayType ScriptArrayType;
typedef struct ScriptCall ScriptCall;
typedef struct ScriptGlobal ScriptGlobal;
typedef struct ScriptGlobalTree ScriptGlobalTree;
typedef struct ScriptMap ScriptMap;
typedef struct ScriptMapNode ScriptMapNode;
typedef struct ScriptMapPair ScriptMapPair;
typedef struct ScriptMapTree ScriptMapTree;
typedef struct ScriptMapType ScriptMapType;
typedef struct ScriptProgram ScriptProgram;
typedef struct ScriptTypeHandler ScriptTypeHandler;
typedef union ScriptValue ScriptValue;
typedef struct ScriptVariant ScriptVariant;
typedef struct ScriptVm ScriptVm;
typedef struct UnkArray_0206d568 UnkArray_0206d568;
typedef struct UnkHandle_02069f08 UnkHandle_02069f08;
typedef struct UnkHandle_0206cac0 UnkHandle_0206cac0;
typedef struct UnkHandle_0206cc18 UnkHandle_0206cc18;
typedef struct UnkHandle_0206d060 UnkHandle_0206d060;
typedef struct UnkHandle_0206d0e8 UnkHandle_0206d0e8;
typedef struct UnkHandle_0206d248 UnkHandle_0206d248;
typedef struct UnkHandle_0206d568 UnkHandle_0206d568;
typedef struct UnkHandler_0206d0e8 UnkHandler_0206d0e8;
typedef struct UnkNode_0206d678 UnkNode_0206d678;
typedef struct UnkNode_0206d6ec UnkNode_0206d6ec;
typedef struct UnkNode_0206d7b4 UnkNode_0206d7b4;
typedef struct UnkNode_0206d804 UnkNode_0206d804;
typedef struct UnkNode_0206d860 UnkNode_0206d860;
typedef struct UnkNode_0206d8c0 UnkNode_0206d8c0;
typedef struct UnkNode_0206d988 UnkNode_0206d988;
typedef struct UnkObj_0206c3e4 UnkObj_0206c3e4;
typedef struct UnkObj_0206cac0 UnkObj_0206cac0;
typedef struct UnkObj_0206ceb4 UnkObj_0206ceb4;
typedef struct UnkObj_0206d060 UnkObj_0206d060;
typedef struct UnkSrc_0206cdf4_ScriptArrayType_Create UnkSrc_0206cdf4_ScriptArrayType_Create;
typedef struct UnkStruct_func_02069a8c UnkStruct_func_02069a8c;
typedef struct UnkStruct_func_02069acc UnkStruct_func_02069acc;
typedef struct UnkTab_0206cf10 UnkTab_0206cf10;
typedef struct UnkTab_0206cf6c UnkTab_0206cf6c;
typedef struct UnkTable_0206d0e8 UnkTable_0206d0e8;
typedef struct UnkVal_02069f08 UnkVal_02069f08;
typedef struct UnkVal_0206a698 UnkVal_0206a698;
typedef struct UnkVal_0206b4d4 UnkVal_0206b4d4;
typedef struct UnkVal_0206cb24 UnkVal_0206cb24;
typedef struct UnkVal_0206cb7c UnkVal_0206cb7c;
typedef struct UnkVal_0206cc28 UnkVal_0206cc28;
typedef struct UnkVal_0206cc7c UnkVal_0206cc7c;
typedef struct UnkVal_0206ccb4 UnkVal_0206ccb4;
typedef struct UnkVal_0206ccec UnkVal_0206ccec;
typedef struct UnkVal_0206cd30 UnkVal_0206cd30;
typedef struct UnkVal_0206d07c UnkVal_0206d07c;
typedef struct UnkVal_0206d1ac UnkVal_0206d1ac;
typedef struct UnkVal_0206d2d0 UnkVal_0206d2d0;
typedef struct UnkVal_0206d2fc UnkVal_0206d2fc;
typedef struct UnkVal_0206d32c UnkVal_0206d32c;
typedef struct UnkVal_0206d398 UnkVal_0206d398;
typedef struct UnkVal_0206d448 UnkVal_0206d448;
typedef struct UnkVal_0206d4d4 UnkVal_0206d4d4;
typedef struct UnkVal_0206d568 UnkVal_0206d568;
typedef struct UnkVal_func_0206c1e8 UnkVal_func_0206c1e8;
typedef struct UnkVal_func_0206c21c UnkVal_func_0206c21c;
typedef struct UnkVar_0206c6fc UnkVar_0206c6fc;
typedef struct UnkVar_w15 UnkVar_w15;
typedef struct UnkVm_0206a698 UnkVm_0206a698;
typedef struct UnkVm_0206b4d4 UnkVm_0206b4d4;
typedef struct UnkVm_0206c460 UnkVm_0206c460;
typedef struct UnkVm_0206c5a0 UnkVm_0206c5a0;
typedef struct UnkVm_0206c85c UnkVm_0206c85c;
typedef struct UnkVm_0206c8c0 UnkVm_0206c8c0;
typedef struct UnkVm_0206c950 UnkVm_0206c950;
typedef struct UnkW_0206c5a0 UnkW_0206c5a0;
typedef struct VMRefString VMRefString;

typedef enum ScriptVariantType {
    SCRIPT_NONE = 0,
    SCRIPT_FLOAT = 1,
    SCRIPT_INT = 2,
    SCRIPT_UINT = 3,
    SCRIPT_FUNCTION = 4,
    SCRIPT_STRING = 5,
    SCRIPT_CONST_STRING = 6,
    SCRIPT_NATIVE = 7,
    SCRIPT_ARRAY = 8,
    SCRIPT_MAP = 9
} ScriptVariantType;

union ScriptValue {
    /* 000 */ s32 i;
    /* 000 */ u32 u;
    /* 000 */ float f;
    /* 000 */ const char *text;
    /* 000 */ ScriptArray *array;
    /* 000 */ ScriptMap *map;
    /* 000 */ void *pointer;
};

struct ScriptVariant {
    /* 000 */ u32 value;
    /* 004 */ u32 type;  /* ScriptType */
};

struct ScriptArray {
    /* 000 */ s32 count;
    /* 004 */ s32 capacity;
    /* 008 */ ScriptVariant *items;  /* in a file: offset from this field | 1 */
    /* 00c */ u16 refCount;  /* SCRIPT_REF_CONST: constant of a program, never changed or freed */
    /* 00e */ u16 pad_e;
};

struct ScriptTypeHandler {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u32 typeId;  /* place in sScriptTypeHandlers */
    /* 008 */ u8 unk_8;  /* 1, never read here */
    /* 009 */ u8 pad_9[0x3];
    /* 00c */ const char *name;  /* used in the messages of the machine */
};

struct ScriptArrayType {
    /* 000 */ ScriptTypeHandler base;
};

struct ScriptCall {
    /* 000 */ u32 functionId;  /* library << 8 | index; for ScriptTypeHandler::Create the second byte of opcode 34 */
    /* 004 */ u8 isFirstCall;  /* 0 when a waiting native is called again */
    /* 005 */ u8 pad_5[3];
    /* 008 */ const u8 *argTypes;  /* may be 0: Create then makes nil elements */
    /* 00c */ ScriptValue *args;  /* may be 0 */
    /* 010 */ s32 argCount;
    /* 014 */ ScriptVariant result;
};

struct ScriptGlobal {
    /* 000 */ s32 height;
    /* 004 */ ScriptGlobal *left;
    /* 008 */ ScriptGlobal *right;
    /* 00c */ ScriptGlobal *parent;
    /* 010 */ s32 refCount;  /* number of loaded programs that list it (1 when an opcode creates it), -1 = never freed */
    /* 014 */ u32 key;
    /* 018 */ ScriptVariant value;
};

struct ScriptGlobalTree {
    /* 000 */ ScriptGlobal *root;
};

struct ScriptMapTree {
    /* 000 */ ScriptMapNode *root;
};

struct ScriptMap {
    /* 000 */ s32 count;
    /* 004 */ ScriptMapTree tree;  /* used when refCount != SCRIPT_REF_CONST */
    /* 008 */ ScriptMapPair *pairs;  /* constant maps only, sorted by key; in a file: offset from this field | 1 */
    /* 00c */ u16 refCount;
    /* 00e */ u16 pad_e;
};

struct ScriptMapNode {
    /* 000 */ s32 height;
    /* 004 */ ScriptMapNode *left;
    /* 008 */ ScriptMapNode *right;
    /* 00c */ ScriptMapNode *parent;
    /* 010 */ ScriptVariant key;
    /* 018 */ ScriptVariant value;
};

struct ScriptMapPair {
    /* 000 */ ScriptVariant key;
    /* 008 */ ScriptVariant value;
};

struct ScriptMapType {
    /* 000 */ ScriptTypeHandler base;
};

struct ScriptProgram {
    /* 000 */ char magic [8];  /* "smos" "binL" */
    /* 008 */ u32 size;
    /* 00c */ u32 codeOffset;  /* 50 */
    /* 010 */ u32 codeSize;
    /* 014 */ u32 functionsOffset;  /* {count, {key, code offset}[]} sorted by key */
    /* 018 */ u32 constantsOffset;  /* {count, {value, type | 80}[]} */
    /* 01c */ u32 globalsOffset;  /* {count, key[]} */
    /* 020 */ s32 stackGrowth;
    /* 024 */ u32 unk_24;  /* a hash */
    /* 028 */ s32 mainLocalCount;  /* nil entries pushed before the main code runs */
    /* 02c */ u32 sourceFilesOffset;  /* offsets of source file names for the error text (ScriptVm_SetSourceLine) */
    /* 030 */ u32 sourceFileCount;  /* not read by the code */
    /* 034 */ u32 mainSourceNameOffset;  /* not read by the code */
    /* 038 */ u32 isRelocated;  /* constants already changed to pointers */
    /* 03c */ u32 unk_3c[4];
    /* 04c */ s32 useCount;  /* machines that run the program */
};

struct ScriptVm {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ const u8 *ip;
    /* 008 */ ScriptProgram *program;
    /* 00c */ u32 *values;  /* value stack */
    /* 010 */ u8 *types;  /* type stack */
    /* 014 */ u16 capacity;
    /* 016 */ u16 top;  /* number of entries */
    /* 018 */ u16 frameBase;
    /* 01a */ u8 pad_1a[2];
    /* 01c */ const char *sourceFile;  /* +1c for messages */
    /* 020 */ s32 sourceLine;
    /* 024 */ s32 state;  /* ScriptState */
};

struct VMRefString {
    /* 000 */ u16 refCount;  /* freed at 0 */
    /* 002 */ char text [];  /* a variant points here, so the code uses value - 2 */
};

struct UnkObj_0206cac0 {
    u8 pad0[0xc];
    u16 ref;
};

struct UnkHandle_0206cac0 {
    UnkObj_0206cac0 *p;
};

struct UnkVal_0206cb7c {
    u32 a;
};

struct UnkTab_0206cf10 {
    s32 n;
    s32 cap;
    ScriptVariant *e;
};

struct UnkHandle_0206cc18 {
    u32 *p;
};

struct UnkVal_0206ccb4 {
    u32 a;
};

struct UnkVal_0206cc28 {
    u32 a;
};

struct UnkVal_0206cc7c {
    u32 a;
};

struct UnkVal_0206cb24 {
    u32 a;
};

struct UnkTab_0206cf6c {
    s32 n;
    u32 f4;
    ScriptVariant *e;
};

struct UnkVal_0206cd30 {
    u32 a;
};

struct UnkVal_0206ccec {
    u32 a;
};

struct UnkNode_0206d988 {
    u32 f0;
    struct UnkNode_0206d988 *left;
    struct UnkNode_0206d988 *right;
    struct UnkNode_0206d988 *parent;
    u32 f10;
    u32 key;
};

struct UnkNode_0206d860 {
    u32 f0;
    struct UnkNode_0206d860 *left;
    struct UnkNode_0206d860 *right;
    struct UnkNode_0206d860 *parent;
    u32 f10;
    u32 key;
};

struct UnkNode_0206d8c0 {
    u32 f0;
    UnkNode_0206d8c0 *left;
    UnkNode_0206d8c0 *right;
    UnkNode_0206d8c0 *parent;
};

struct UnkNode_0206d804 {
    u32 f0;
    struct UnkNode_0206d804 *left;
    struct UnkNode_0206d804 *right;
    struct UnkNode_0206d804 *parent;
    ScriptVariant key;
};

struct UnkNode_0206d7b4 {
    u32 unk0;
    struct UnkNode_0206d7b4 *next;
};

struct UnkNode_0206d678 {
    u32 f0;
    struct UnkNode_0206d678 *left;
    struct UnkNode_0206d678 *right;
    struct UnkNode_0206d678 *parent;
    ScriptVariant key;
};

struct UnkNode_0206d6ec {
    u32 f0;
    UnkNode_0206d6ec *left;
    UnkNode_0206d6ec *right;
    UnkNode_0206d6ec *parent;
};

struct UnkObj_0206d060 {
    u8 pad0[0xc];
    u16 ref;
};

struct UnkHandle_0206d060 {
    UnkObj_0206d060 *p;
};

struct UnkVal_0206d1ac {
    u32 a;
};

struct UnkHandle_0206d568 {
    u32 v;
};

struct UnkVal_0206d568 {
    UnkHandle_0206d568 h;
    u32 type;
};

struct UnkArray_0206d568 {
    u8 pad0[8];
    u8 *types;
    u32 *vals;
    s32 count;
    UnkVal_0206d568 f14;
};

struct UnkHandle_0206d248 { u32 *p; };

struct UnkVal_0206d398 {
    u32 a;
};

struct UnkVal_0206d2d0 {
    u32 a;
};

struct UnkVal_0206d32c {
    u32 a;
};

struct UnkVal_0206d2fc {
    u32 a;
};

struct UnkTable_0206d0e8 {
    s32 count;
    u8 f4[4];
    ScriptMapPair *arr;
    u16 fc;
};

struct UnkHandle_0206d0e8 {
    UnkTable_0206d0e8 *t;
};

struct UnkVal_0206d07c {
    u32 a;
};

struct UnkVal_0206d4d4 {
    u32 a;
};

struct UnkVal_0206d448 {
    u32 a;
};

struct UnkObj_0206c3e4 {
    u8 pad0[0x14];
    u32 f14;
};

struct UnkStruct_func_02069a8c {
    u32 f0;
    u32 f4;
};

struct UnkStruct_func_02069acc {
    u32 f0;
    u32 f4;
};

struct UnkVal_func_0206c1e8 { u8 *p; };

struct UnkVal_func_0206c21c { u8 *p; };

struct UnkVar_0206c6fc {
    union {
        float f;
        s32 i;
        u32 u;
        const char *s;
    } v;
    u32 type;
};

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */
struct UnkVar_w15 {
    s32 a;
    s32 b;
};

typedef void (*UnkConv_0206c790)(ScriptVm *vm);

struct UnkHandle_02069f08 {
    u32 v;
};

struct UnkVal_02069f08 {
    UnkHandle_02069f08 h;
    u32 type;
};

struct UnkVal_0206a698 { u32 v; };

struct UnkVm_0206a698 {
    u8 pad0[0xc];
    UnkVal_0206a698 *vals;
    u8 *types;
    u8 pad14[2];
    u16 sp;
};

struct UnkW_0206c5a0 { u32 w; };

struct UnkVm_0206c5a0 {
    u32 f0;
    u32 f4;
    u32 f8;
    UnkW_0206c5a0 *fc;
    u8 *f10;
    u16 cap;
    u16 sp;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kScriptOperators[];
extern u8 sNextScriptTypeId[];
extern ScriptVariant kScriptNil;
extern ScriptArrayType gScriptArrayType;
extern ScriptMapType sScriptMapType;
extern u8 kScriptTypeNames[];
extern u8 ScriptVm_vtable[];
extern u8 ScriptArrayType_vtable[];
extern u8 ScriptTypeHandler_vtable[];
extern u8 ScriptMapType_vtable[];
extern UnkConv_0206c790 kScriptUnaryOps[][6];
extern u8 sScriptTypeHandlers[];
extern u8 data_0210bef0[];
extern char data_0210bf00[];
extern u8 data_0210bf04[];
extern u8 data_0210bf08[];
extern char data_0210bf0c[];
extern char data_0210bf10[];
extern char data_0210bf18[];
extern u8 data_0210bf20[];
extern u8 data_0210bf38[];
extern char data_0210bf50[];
extern char data_0210bf58[];
extern u8 data_0210bf64[];
extern u8 data_0210bf70[];
extern u8 data_0210bf8c[];
extern u8 data_0210bf94[];
extern char data_0210bfa0[];
extern char data_0210bfcc[];
extern u8 data_0210bff4[];
extern u8 data_0210c000[];
extern char data_0210c008[];
extern char data_0210c010[];
extern char data_0210c014[];
extern u8 data_0210c018[];
extern char data_0210c01c[];
extern char data_0210c024[];
extern u8 sScriptGlobals[];
extern u8 sScriptNilDtorNode[];

s32 ScriptTypeHandler_ctor(u8 *p0, s32 p1, s32 p2);
void ScriptTypeHandler_dtor(void);
s32 ScriptTypeHandler_deletingDtor(s32 p0);
void ScriptTypeHandler_dtorBase(void);
s32 ScriptTypeHandler_GetName(u8 *p0);
s32 ScriptTypeHandler_unk_02069a68(void);
s32 ScriptTypeHandler_unk_02069a6c(void);
void ScriptTypeHandler_AddRef(void);
void ScriptTypeHandler_Release(void);
void ScriptTypeHandler_Print(s32 p0, s32 p1);
s32 ScriptTypeHandler_Convert(void);
BOOL ScriptTypeHandler_BinaryOp(void *a0, void *a1, s32 msg, UnkStruct_func_02069a8c *a, UnkStruct_func_02069a8c *b, void *c);
BOOL ScriptTypeHandler_BinaryOpRight(void *a0, void *a1, s32 msg, UnkStruct_func_02069acc *a, UnkStruct_func_02069acc *b, void *c);
BOOL ScriptTypeHandler_UnaryOp(void *a, void *b, s32 type, void *d, void *out);
s32 ScriptTypeHandler_ToBool(void);
s32 ScriptTypeHandler_GetCount(void);
s32 ScriptTypeHandler_GetKeys(void);
s32 ScriptTypeHandler_IterBegin(void);
void ScriptTypeHandler_IterNext(void);
s32 ScriptTypeHandler_IterGet(void);
s32 ScriptTypeHandler_unk_02069b3c(void);
s32 ScriptTypeHandler_unk_02069b40(void);
void ScriptTypeHandler_unk_02069b44(void);
s32 ScriptTypeHandler_unk_02069b48(void);
s32 ScriptTypeHandler_GetElement(void);
s32 ScriptTypeHandler_SetElement(void);
s32 ScriptTypeHandler_RemoveElement(void);
void ScriptTypeHandler_Relocate(void);
s32 ScriptTypeHandler_Create(void);
void ScriptTypeHandler_SetTypeId(u8 *p0, s32 p1);
s32 ScriptTypeHandler_Register(s32 p0, s32 p1);
s32 ScriptTypeHandler_FindForRef(s32 p0);
s32 ScriptTypeHandler_Find(s32 p0);
float ScriptVm_PopFloat(ScriptVm *vm);
s32 ScriptVm_PopInt(ScriptVm *vm);
BOOL ScriptVm_PopBool(UnkVm_0206b4d4 *vm);
u32 ScriptVm_PopUint(ScriptVm *vm);
void ScriptVm_PopString(UnkVal_02069f08 *out, ScriptVm *vm);
void ScriptVm_PopVariant(u8 *p0, u8 *p1);
float ScriptVm_PopFloatThunk(ScriptVm *vm);
s32 ScriptVm_PopIntThunk(ScriptVm *vm);
BOOL ScriptVm_PopBoolThunk(ScriptVm *vm);
u32 ScriptVm_PopUintThunk(ScriptVm *vm);
s32 ScriptVariant_ToInt(const UnkVar_w15 *v);
s32 ScriptOp_PopInt(void *vm);
float ScriptOp_PopFloat(void *vm);
u32 ScriptOp_PopUint(void *vm);
void ScriptOp_PopString(ScriptVariant *out, void *vm);
BOOL ScriptOp_PopBool(void *vm);
s32 ScriptVm_Alloc(s32 p0, s32 p1, s32 p2);
void ScriptVm_Free(s32 p0, s32 p1);
void ScriptOp_Nop(void);
void ScriptOp_Not(s32 p0);
void ScriptOp_ToString(void *vm);
void ScriptOp_ToHash(void *vm);
void ScriptOp_LessIntUint(s32 p0);
void ScriptOp_LessUintInt(s32 p0);
void ScriptOp_LessEqualIntUint(s32 p0);
void ScriptOp_LessEqualUintInt(s32 p0);
void ScriptOp_GreaterIntUint(s32 p0);
void ScriptOp_GreaterUintInt(s32 p0);
void ScriptOp_GreaterEqualIntUint(s32 p0);
void ScriptOp_GreaterEqualUintInt(s32 p0);
void ScriptOp_EqualString(void *vm);
void ScriptOp_NotEqualString(void *vm);
void ScriptOp_LogicalAnd(void *vm);
void ScriptOp_LogicalOr(void *vm);
void ScriptOp_ConcatNilString(void *vm);
void ScriptOp_ConcatString(void *vm);
void ScriptOp_False(s32 p0);
void ScriptOp_True(s32 p0);
void ScriptOp_Nil(s32 p0);
int ScriptVm_FormatFloat(char *buf, float x);
s32 ScriptVm_FormatInt(s32 p0, s32 p1);
s32 ScriptVm_FormatUint(s32 p0, s32 p1);
void ScriptVm_PushStackValue(UnkVm_0206a698 *vm, u32 idx);
void ScriptVm_PopToStackSlot(u8 *p0, s32 p1);
void ScriptVm_PopN(ScriptVm *vm, u32 n);
void ScriptVm_PrintVariant(ScriptVm *out, ScriptVariant *v);
void ScriptOp_NegFloat(s32 p0);
void ScriptOp_NegInt(s32 p0);
void ScriptOp_NegUint(s32 p0);
void ScriptOp_ToFloat(s32 p0);
void ScriptOp_ToInt(s32 p0);
void ScriptOp_ToUint(s32 p0);
void ScriptOp_BitNotUint(s32 p0);
void ScriptOp_BitNotFloat(s32 p0);
void ScriptOp_BitNotInt(s32 p0);
void ScriptOp_MulFloat(s32 p0);
void ScriptOp_MulInt(void *vm);
void ScriptOp_MulUintInt(void *vm);
void ScriptOp_MulUint(void *vm);
void ScriptOp_MulIntUint(void *vm);
void ScriptOp_DivFloat(s32 p0);
void ScriptOp_DivInt(s32 p0);
void ScriptOp_DivUint(s32 p0);
void ScriptOp_DivUintInt(s32 p0);
void ScriptOp_DivIntUint(s32 p0);
void ScriptOp_ModInt(s32 p0);
void ScriptOp_ModUint(s32 p0);
void ScriptOp_ModUintInt(s32 p0);
void ScriptOp_ModIntUint(s32 p0);
void ScriptOp_AddFloat(s32 p0);
void ScriptOp_AddInt(s32 p0);
void ScriptOp_AddUint(s32 p0);
void ScriptOp_ConcatStringFloat(void *vm);
void ScriptOp_AddUintInt(s32 p0);
void ScriptOp_ConcatStringInt(void *vm);
void ScriptOp_AddIntUint(s32 p0);
void ScriptOp_ConcatStringUint(void *vm);
void ScriptOp_ConcatFloatString(void *vm);
void ScriptOp_ConcatIntString(void *vm);
void ScriptOp_ConcatUintString(void *vm);
void ScriptOp_SubFloat(s32 p0);
void ScriptOp_SubInt(s32 p0);
void ScriptOp_SubUint(s32 p0);
void ScriptOp_SubUintInt(s32 p0);
void ScriptOp_SubIntUint(s32 p0);
void ScriptOp_ShiftLeftInt(s32 p0);
void ScriptOp_ShiftLeftUint(s32 p0);
void ScriptOp_ShiftLeftUintInt(s32 p0);
void ScriptOp_ShiftLeftIntUint(s32 p0);
void ScriptOp_ShiftRightInt(s32 p0);
void ScriptOp_ShiftRightUint(s32 p0);
void ScriptOp_ShiftRightUintInt(s32 p0);
void ScriptOp_ShiftRightIntUint(s32 p0);
void ScriptOp_LessFloat(void *vm);
void ScriptOp_LessInt(s32 p0);
void ScriptOp_LessUint(s32 p0);
void ScriptOp_LessEqualFloat(void *vm);
void ScriptOp_LessEqualInt(s32 p0);
void ScriptOp_LessEqualUint(s32 p0);
void ScriptOp_GreaterFloat(void *vm);
void ScriptOp_GreaterInt(s32 p0);
void ScriptOp_GreaterUint(s32 p0);
void ScriptOp_GreaterEqualFloat(void *vm);
void ScriptOp_GreaterEqualInt(s32 p0);
void ScriptOp_GreaterEqualUint(s32 p0);
void ScriptOp_EqualFloat(void *vm);
void ScriptOp_EqualInt(s32 p0);
void ScriptOp_EqualUint(s32 p0);
void ScriptOp_NotEqualFloat(void *vm);
void ScriptOp_NotEqualInt(s32 p0);
void ScriptOp_NotEqualUint(s32 p0);
void ScriptOp_BitAnd(s32 p0);
void ScriptOp_BitAndFloatInt(s32 p0);
void ScriptOp_BitXor(s32 p0);
void ScriptOp_BitOr(s32 p0);
s32 ScriptType_GetName(s32 p0);
s32 ScriptVariant_GetTypeName(u8 *p0);
void ScriptVm_ReportUnaryError(s32 p0, s32 p1, s32 p2);
void ScriptVm_ReportBinaryError(s32 p0, s32 p1, s32 p2, s32 p3);
u32 ScriptIp_ReadU32(s8 **pp);
s16 ScriptIp_ReadS16(s8 **pp);
s32 ScriptIp_ReadU8(u8 *p0);
float ScriptIp_ReadFloat(s8 **pp);
void ScriptIp_Skip(u8 *p0, s32 p1);
void ScriptIp_Set(u8 *p0, s32 p1);
void ScriptVariant_Relocate(ScriptVariant *e);
void ScriptVm_ctor(u8 *p0);
s32 ScriptVm_dtor(u8 *p0);
s32 ScriptVm_deletingDtor(u8 *p0);
s32 ScriptVm_dtorBase(u8 *p0);
void ScriptProgram_Relocate(ScriptProgram *o);
void ScriptVm_SetProgram(u8 *p0, s32 p1);
void ScriptVm_unk_0206b4b0(void);
void ScriptVm_ClearProgram(u8 *p0);
s32 ScriptVm_Execute(UnkVm_0206b4d4 *vm, UnkVal_0206b4d4 *out, s32 a);
void ScriptVariant_AddRef(u8 *p0);
void ScriptVariant_Release(u8 *p0);
void ScriptValue_AddRef(UnkVal_func_0206c1e8 v, u8 type);
void ScriptValue_Release(UnkVal_func_0206c21c v, u8 type);
void ScriptVm_AssignProgram(u8 *p0, u8 *p1);
s32 ScriptOperator_GetInfo(s32 p0);
s32 ScriptVm_ContinueExecution(ScriptVm *vm, void *out, s32 a);
s32 ScriptVm_Resume(ScriptVm *o, s32 a, s32 b);
s32 ScriptVm_CallMain(ScriptVm *vm, s32 a, s32 b);
s32 ScriptVm_CallFunction(ScriptVm *vm, s32 a, s32 b, s32 off);
s32 ScriptProgram_FindFunction(u32 key, UnkObj_0206c3e4 *o, void *unused);
s32 ScriptVm_FindFunctionByKey(u8 *p0, s32 p1);
s32 ScriptVm_FindFunction(s32 p0, s32 p1);
void ScriptVm_GrowStack(UnkVm_0206c460 *vm);
void ScriptVm_PushFloat(u8 *p0, float p1);
void ScriptVm_PushInt(u8 *p0, s32 p1);
void ScriptVm_PushUint(u8 *p0, s32 p1);
void ScriptVm_PushConstString(u8 *p0, s32 p1);
void ScriptVm_PushRefString(u8 *p0, s32 p1);
void ScriptVm_PushVariant(UnkVm_0206c5a0 *vm, const ScriptVariant *v);
void VMRefString_AddRef(u8 *p0);
void VMRefString_Release(u8 *p0);
void ScriptValue_ctorPointer(u8 *p0, s32 p1);
s32 ScriptValue_ctorText(u8 *p0, s32 p1);
void ScriptVariant_SetValue(u8 *p0, u8 *p1, s32 p2);
void ScriptVariant_Assign(u8 *p0, u8 *p1);
void ScriptVariant_SetFloat(u8 *p0, float p1);
void ScriptVariant_SetInt(u8 *p0, s32 p1);
void ScriptVariant_SetLong(u8 *p0, s32 p1);
void ScriptVariant_SetUint(u8 *p0, s32 p1);
void ScriptVariant_SetUlong(u8 *p0, s32 p1);
void ScriptVariant_SetConstString(ScriptVariant *v, void *p);
void ScriptVariant_SetString(ScriptVariant *v, s32 x);
void ScriptVariant_SetRefString(u8 *p0, s32 p1);
BOOL ScriptVariant_Less(UnkVar_0206c6fc *a, UnkVar_0206c6fc *b);
ScriptVariant *ScriptVariant_ctorCopy(ScriptVariant *d, const ScriptVariant *s);
s32 ScriptVariant_dtor(s32 p0);
void ScriptVm_ConvertTop(ScriptVm *vm, s32 t);
void ScriptVm_ClearStack(UnkVm_0206c85c *vm);
u32 ScriptData_ReadU32(u8 **pp);
void ScriptVm_AcquireGlobals(UnkVm_0206c8c0 *vm);
void ScriptVm_ReleaseGlobals(UnkVm_0206c950 *vm);
s32 VMRefString_Create(s32 p0);
u8 *VMRefString_CreateWithLength(const char *src, u32 len);
s32 VMRefString_Alloc(s32 p0);
void ScriptVm_Print(u8 *p0, s32 p1);
void ScriptVm_Printf(void *o, const char *fmt, ...);
void ScriptVm_VPrintf(void *o, const char *fmt, __builtin_va_list va);
void ScriptVm_SetSourceLine(ScriptVm *vm, s32 idx, s32 x);
s32 ScriptArrayType_dtor(s32 p0);
s32 ScriptArrayType_ctor(u8 *p0);
s32 ScriptArrayType_unk_0206cabc(void);
void ScriptArrayType_AddRef(void *a, UnkHandle_0206cac0 h);
void ScriptArrayType_Release(void *self, UnkVal_0206cb24 v);
void ScriptArrayType_Print(void *self, void *out, UnkVal_0206cb24 v);
BOOL ScriptArrayType_Convert(void *self, UnkVal_0206cb7c v, s32 type, void *out);
BOOL ScriptArrayType_BinaryOp(void *self, void *a, s32 op, ScriptVariant *b, ScriptVariant *c, ScriptVariant *out);
BOOL ScriptArrayType_BinaryOpRight(void *self, void *a, s32 op, ScriptVariant *b, ScriptVariant *c, ScriptVariant *out);
s32 ScriptArrayType_UnaryOp(void);
s32 ScriptArrayType_ToBool(void);
BOOL ScriptArrayType_GetCount(void *a, UnkHandle_0206cc18 h, u32 *out);
BOOL ScriptArrayType_GetKeys(void *self, UnkVal_0206cc28 v, void *vm);
s32 ScriptArrayType_IterBegin(void);
void ScriptArrayType_IterNext(s32 p0, s32 p1, u8 *p2);
BOOL ScriptArrayType_IterGet(void *self, UnkVal_0206cc7c v, s32 idx, ScriptVariant *key, ScriptVariant *val);
BOOL ScriptArrayType_GetElement(void *self, UnkVal_0206ccb4 v, ScriptVariant *key, ScriptVariant *out);
BOOL ScriptArrayType_SetElement(void *self, UnkVal_0206ccec v, ScriptVariant *key, ScriptVariant *src);
BOOL ScriptArrayType_RemoveElement(void *self, UnkVal_0206cd30 v, ScriptVariant *key);
void ScriptArrayType_Relocate(void *self, u32 *pv);
BOOL ScriptArrayType_Create(ScriptArrayType *self, UnkSrc_0206cdf4_ScriptArrayType_Create *src);
BOOL ScriptArrayType_CreateArray(UnkObj_0206ceb4 *o, ScriptVariant *out, s32 n);
s32 ScriptArrayType_GetLength(s32 p0, u8 *p1);
ScriptVariant *ScriptArrayType_GetAt(void *a, UnkTab_0206cf10 **h, s32 i);
void ScriptArrayType_SetAt(s32 p0, u8 *p1, s32 p2, s32 p3);
void ScriptArrayType_Append(s32 p0, u8 *p1, s32 p2);
void ScriptArrayType_RemoveAt(void *self, UnkTab_0206cf6c **pv, s32 i);
void ScriptArray_Grow(ScriptArray *t, s32 n);
s32 ScriptMapType_dtor(s32 p0);
s32 ScriptMapType_ctor(u8 *p0);
s32 ScriptMapType_unk_0206d05c(void);
void ScriptMapType_AddRef(void *a, UnkHandle_0206d060 h);
void ScriptMapType_Release(void *self, UnkVal_0206d07c v);
void ScriptMapType_Print(UnkHandler_0206d0e8 *self, ScriptVm *out, UnkHandle_0206d0e8 h);
BOOL ScriptMapType_Convert(void *self, UnkVal_0206d1ac v, s32 type, void *out);
BOOL ScriptMapType_BinaryOp(void *self, void *a, s32 op, ScriptVariant *b, ScriptVariant *c, ScriptVariant *out);
BOOL ScriptMapType_BinaryOpRight(void *self, void *a, s32 op, ScriptVariant *b, ScriptVariant *c, ScriptVariant *out);
s32 ScriptMapType_UnaryOp(void);
s32 ScriptMapType_ToBool(void);
BOOL ScriptMapType_GetCount(void *a, UnkHandle_0206d248 h, u32 *out);
BOOL ScriptMapType_GetKeys(void *self, UnkVal_0206d2d0 v, void *out);
void *ScriptMapType_IterBegin(void *self, UnkVal_0206d2d0 v);
void ScriptMapType_IterNext(void *self, UnkVal_0206d2fc v, u32 *it);
BOOL ScriptMapType_IterGet(void *self, UnkVal_0206d32c v, s32 it, ScriptVariant *key, ScriptVariant *val);
BOOL ScriptMapType_GetElement(void *self, UnkVal_0206d398 v, ScriptVariant *key, ScriptVariant *out);
BOOL ScriptMapType_SetElement(void *self, UnkVal_0206d448 v, ScriptVariant *key, ScriptVariant *val);
BOOL ScriptMapType_RemoveElement(void *self, UnkVal_0206d4d4 v, ScriptVariant *key);
void ScriptMapType_Relocate(void *self, u32 *pv);
BOOL ScriptMapType_Create(ScriptMapType *self, UnkArray_0206d568 *src);
void ScriptMapTree_Insert(s32 p0, u8 *p1);
BOOL ScriptMapTree_InsertNode(UnkNode_0206d678 **root, UnkNode_0206d678 *node);
BOOL ScriptMapTree_Remove(ScriptMapTree *t, UnkNode_0206d6ec *n);
UnkNode_0206d7b4 *ScriptMapTree_GetFirst(UnkNode_0206d7b4 **head);
ScriptMapNode *ScriptMapTree_GetNext(ScriptMapNode *n);
UnkNode_0206d804 *ScriptMapTree_Find(UnkNode_0206d804 **root, ScriptVariant *key);
void ScriptGlobalTree_Insert(s32 p0, u8 *p1);
BOOL ScriptGlobalTree_InsertNode(UnkNode_0206d860 **root, UnkNode_0206d860 *node);
BOOL ScriptGlobalTree_Remove(ScriptGlobalTree *t, UnkNode_0206d8c0 *n);
UnkNode_0206d988 *ScriptGlobalTree_Find(UnkNode_0206d988 **root, u32 *key);
s32 ScriptArrayType_deletingDtor(s32 p0);
s32 ScriptMapType_deletingDtor(s32 p0);
void ScriptMapTree_Rebalance(ScriptMapNode **root, ScriptMapNode *n);
s32 ScriptMapTree_RotateRight(s32 p0, u8 *p1);
s32 ScriptMapTree_RotateLeft(s32 p0, u8 *p1);
s32 ScriptMapTree_RotateLeftRight(s32 p0, u8 *p1);
s32 ScriptMapTree_RotateRightLeft(s32 p0, u8 *p1);
void ScriptGlobalTree_Rebalance(ScriptGlobal **root, ScriptGlobal *n);
s32 ScriptGlobalTree_RotateRight(s32 p0, u8 *p1);
s32 ScriptGlobalTree_RotateLeft(s32 p0, u8 *p1);
s32 ScriptGlobalTree_RotateLeftRight(s32 p0, u8 *p1);
s32 ScriptGlobalTree_RotateRightLeft(s32 p0, u8 *p1);
s32 ScriptMapTree_UpdateBalance(void *root, ScriptMapNode *n);
void ScriptMapTree_UpdateHeight(void *root, ScriptGlobal *n);
s32 ScriptGlobalTree_UpdateBalance(void *root, ScriptGlobal *n);
void ScriptGlobalTree_UpdateHeight(void *root, ScriptGlobal *n);
u32 _u32_div_f(u32 a, u32 b);
u32 _fsub(u32 a, u32 b);
void __sinit_ScriptVm_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SCRIPT_SCRIPTVM_H */
