#ifndef GAME_MENU_SCRIPTUI_H
#define GAME_MENU_SCRIPTUI_H

#include <nitro/types.h>
#include "base.h"

typedef struct A_Script_SetAnimFrame A_Script_SetAnimFrame;
typedef struct A_Script_SetAnimProgress A_Script_SetAnimProgress;
typedef struct ScriptFunction ScriptFunction;
typedef struct ScriptOperator ScriptOperator;
typedef struct ScriptVm ScriptVm;
typedef struct UnkArg_02055c9c UnkArg_02055c9c;
typedef struct UnkArg_w16 UnkArg_w16;
typedef struct UnkObj_w16 UnkObj_w16;
typedef struct UnkPkt_02055c9c UnkPkt_02055c9c;
typedef struct UnkStruct_w15arg UnkStruct_w15arg;

#define SCRIPT_HEAP_SIZE 0x3800     /* from heap 2, the front-end heap */
#define SCRIPT_KEY_REPEAT_DELAY 16
#define SCRIPT_KEY_REPEAT_RATE  4
#define SCRIPT_TYPE_RELOCATE_FLAG 0x80   /* bit in the type word of constants in the file */

typedef enum ScriptOperatorId {
    SCRIPT_OP_PLUS = 0,
    SCRIPT_OP_MINUS = 1,
    SCRIPT_OP_TO_FLOAT = 2,
    SCRIPT_OP_TO_INT = 3,
    SCRIPT_OP_TO_UINT = 4,
    SCRIPT_OP_TO_STRING = 5,
    SCRIPT_OP_HASH = 6,
    SCRIPT_OP_NOT = 7,
    SCRIPT_OP_BIT_NOT = 8,
    SCRIPT_OP_MUL = 9,
    SCRIPT_OP_DIV = 10,
    SCRIPT_OP_MOD = 11,
    SCRIPT_OP_ADD = 12,
    SCRIPT_OP_SUB = 13,
    SCRIPT_OP_SHL = 14,
    SCRIPT_OP_SHR = 15,
    SCRIPT_OP_LESS = 16,
    SCRIPT_OP_LESS_EQUAL = 17,
    SCRIPT_OP_GREATER = 18,
    SCRIPT_OP_GREATER_EQUAL = 19,
    SCRIPT_OP_EQUAL = 20,
    SCRIPT_OP_NOT_EQUAL = 21,
    SCRIPT_OP_BIT_AND = 22,
    SCRIPT_OP_BIT_XOR = 23,
    SCRIPT_OP_BIT_OR = 24,
    SCRIPT_OP_LOGICAL_AND = 25,
    SCRIPT_OP_LOGICAL_OR = 26
} ScriptOperatorId;

#define SCRIPT_FIRST_BINARY_OP SCRIPT_OP_MUL
#define SCRIPT_CONCAT_NIL_BUFFER 0x80   /* ScriptOp_ConcatNilString */
#define SCRIPT_CONCAT_BUFFER     0x100  /* all other string additions, not checked */
#define SCRIPT_NUMBER_BUFFER     0x40   /* number to text */
#define SCRIPT_FIRST_DYNAMIC_TYPE_ID 16 /* sNextScriptTypeId: id given to a type object that is pushed out of its slot */
#define SCRIPT_REF_CONST 0xffff

typedef enum ScriptOpcode {
    SCRIPT_OPC_END = 0,
    SCRIPT_OPC_PUSH_INT = 1,
    SCRIPT_OPC_PUSH_UINT = 2,
    SCRIPT_OPC_PUSH_FLOAT = 3,
    SCRIPT_OPC_PUSH_CONST_TEXT = 4,
    SCRIPT_OPC_PUSH_CONST_TEXT_AT = 5,
    SCRIPT_OPC_PUSH_STACK_W = 6,
    SCRIPT_OPC_PUSH_STACK_B = 7,
    SCRIPT_OPC_PUSH_STACK_H = 8,
    SCRIPT_OPC_PUSH_CONSTANT_H = 9,
    SCRIPT_OPC_PUSH_ARG_W = 10,
    SCRIPT_OPC_PUSH_ARG_B = 11,
    SCRIPT_OPC_PUSH_ARG_H = 12,
    SCRIPT_OPC_OPERATOR = 13,
    SCRIPT_OPC_POP_STACK_W = 14,
    SCRIPT_OPC_POP_STACK_B = 15,
    SCRIPT_OPC_POP_STACK_H = 16,
    SCRIPT_OPC_CALL_NATIVE = 18,
    SCRIPT_OPC_JUMP_IF_TRUE = 19,
    SCRIPT_OPC_JUMP_IF_FALSE = 20,
    SCRIPT_OPC_JUMP = 21,
    SCRIPT_OPC_PRINT = 22,
    SCRIPT_OPC_PUSH_ZERO = 23,
    SCRIPT_OPC_POP = 24,
    SCRIPT_OPC_POP_N = 25,
    SCRIPT_OPC_CALL = 26,
    SCRIPT_OPC_RETURN = 27,
    SCRIPT_OPC_UNK_28 = 28,
    SCRIPT_OPC_YIELD = 29,
    SCRIPT_OPC_PUSH_ARG_INDEXED = 30,
    SCRIPT_OPC_LENGTH = 31,
    SCRIPT_OPC_TYPE_OF = 32,
    SCRIPT_OPC_CREATE_OBJECT = 34,
    SCRIPT_OPC_GET_ELEMENT = 35,
    SCRIPT_OPC_SET_ELEMENT_STACK = 36,
    SCRIPT_OPC_DEBUG = 37,
    SCRIPT_OPC_LINE = 38,
    SCRIPT_OPC_POP_LOCAL_H = 39,
    SCRIPT_OPC_SET_ELEMENT_LOCAL = 40,
    SCRIPT_OPC_PUSH_LOCAL_H = 41,
    SCRIPT_OPC_REMOVE_ELEMENT = 42,
    SCRIPT_OPC_PUSH_TEXT = 43,
    SCRIPT_OPC_PUSH_TEXT_AT = 44,
    SCRIPT_OPC_POP_GLOBAL = 45,
    SCRIPT_OPC_SET_ELEMENT_GLOBAL = 46,
    SCRIPT_OPC_PUSH_GLOBAL = 47,
    SCRIPT_OPC_PUSH_NIL = 49,
    SCRIPT_OPC_CALL_NATIVE_DEBUG = 50,
    SCRIPT_OPC_YIELD_DEBUG = 51,
    SCRIPT_OPC_CALL_DEBUG = 52,
    SCRIPT_OPC_UNK_53 = 53,
    SCRIPT_OPC_FIRST_OPERATOR = 54,
    SCRIPT_OPC_PUSH_INT_S8 = 81,
    SCRIPT_OPC_PUSH_INT_S16 = 82,
    SCRIPT_OPC_PUSH_INT_U8 = 83,
    SCRIPT_OPC_PUSH_INT_U16 = 84,
    SCRIPT_OPC_PUSH_UINT_U8 = 85,
    SCRIPT_OPC_PUSH_UINT_U16 = 86,
    SCRIPT_OPC_PUSH_LOCAL_B = 87,
    SCRIPT_OPC_PUSH_CONSTANT_B = 88,
    SCRIPT_OPC_RETURN_89 = 89,
    SCRIPT_OPC_GET_KEYS = 90,
    SCRIPT_OPC_CALL_DYNAMIC = 91,
    SCRIPT_OPC_CALL_DYNAMIC_DEBUG = 92,
    SCRIPT_OPC_PUSH_FUNCPTR = 93
} ScriptOpcode;

struct ScriptFunction {
    /* 000 */ u32 key;
    /* 004 */ s32 codeOffset;
};

struct ScriptOperator {
    /* 000 */ s32 id;
    /* 004 */ s32 precedence;  /* 0 unary and casts, 1 * / %, 2 + -, 3 shifts, 4 < <= > >=, 5 == !=, 6 &, 7 ^, 8 |, 9 && || */
    /* 008 */ s32 isBinary;
    /* 00c */ const char *text;
};

typedef void (*ScriptOpFunc)(ScriptVm *vm);

struct UnkArg_w16 {
    u8 pad0[4];
    u8 flag;       /* 0x04: set/commit phase */
    u8 pad5[3];
    u8 *bytes;     /* 0x08 */
    s32 *val;      /* 0x0c */
    s32 mode;      /* 0x10: value count */
    u8 f14[4];     /* 0x14: object passed to ScriptVariant_SetInt */
};

/* menu object (1st param) */
struct UnkObj_w16 {
    u8 pad0[0x24];
    s32 state;     /* 0x24 */
};

struct A_Script_SetAnimFrame { u8 pad[0xc]; s32 *val; s32 mode; };

struct A_Script_SetAnimProgress { u8 pad[0xc]; s32 *val; s32 mode; };

struct UnkPkt_02055c9c {
    u32 id;
    float a;
    float b;
    float c;
    float d;
};

struct UnkArg_02055c9c {
    u8 pad0[0xc];
    UnkPkt_02055c9c *pkt;
    s32 mode;
};

#ifdef __cplusplus
extern "C" {
#endif

void Script_LoadScene(s32 p0, UnkStruct_w15arg *p1);
void Script_UnloadScene(s32 p0, u8 *p1);
void Script_unk_0205599c(void);
void Script_unk_020559a0(void);
void Script_PauseScene(s32 p0, u8 *p1);
void Script_ResumeScene(s32 p0, u8 *p1);
void Script_DisableScene(s32 p0, u8 *p1);
void Script_EnableScene(s32 p0, u8 *p1);
void Script_PlayAnim(s32 p0, UnkStruct_w15arg *p1);
void Script_PlayLoopingAnim(s32 p0, UnkStruct_w15arg *p1);
void Script_PlayAnimTo(s32 p0, u8 *p1);
void Script_PlayAnimAndWait(UnkObj_w16 *o, UnkArg_w16 *p1);
void Script_IsAnimFinished(s32 p0, UnkStruct_w15arg *p1);
void Script_PauseAnim(s32 p0, u8 *p1);
void Script_SetAnimFrame(s32 p0, A_Script_SetAnimFrame *p1);
void Script_SetAnimProgress(s32 p0, A_Script_SetAnimProgress *p1);
void Script_ShowObject(s32 p0, u8 *p1);
void Script_HideObject(s32 p0, u8 *p1);
void Script_SetTextSource(s32 p0, UnkStruct_w15arg *p1);
void Script_SetText(s32 p0, UnkStruct_w15arg *p1);
void Script_SetObjectAlpha(s32 p0, u8 *p1);
void Script_SetObjectColour(void *unused, UnkArg_02055c9c *arg);
void Script_SetObjectPosition(s32 p0, u8 *p1);
void Script_SetObjectScale(s32 p0, u8 *p1);
void Script_SetObjectRotation(s32 p0, u8 *p1);
void Script_SetTexture(s32 p0, UnkStruct_w15arg *p1);
void Script_LoadTextureFile(UnkObj_w16 *o, UnkArg_w16 *p1);
void Script_IsTextureLoading(s32 p0, u8 *p1);
void Script_IsPointInHitArea(s32 p0, u8 *p1);
void Script_IsPointInPointerArea(s32 p0, u8 *p1);
void Script_IsPointInBounds(s32 p0, UnkStruct_w15arg *p1);
void Script_GetObjectText(s32 p0, u8 *p1);
void Script_GetSceneString(s32 p0, UnkStruct_w15arg *p1);
void Script_ReplaceFont(s32 p0, u8 *p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTUI_H */
