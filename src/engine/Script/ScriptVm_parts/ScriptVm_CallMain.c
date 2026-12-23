// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "base.h"

typedef struct ScriptProgram ScriptProgram;
typedef struct ScriptVm ScriptVm;
typedef struct UnkVar_w15 UnkVar_w15;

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

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */
struct UnkVar_w15 {
    s32 a;
    s32 b;
};

extern "C" {

}
extern "C" UnkVar_w15 kScriptNil;
extern "C" s32 ScriptVm_Execute(ScriptVm *vm, UnkVar_w15 *out, s32 a);
extern "C" void ScriptVm_PushVariant(ScriptVm *vm, UnkVar_w15 *v);
extern "C" void ScriptVm_PushInt(ScriptVm *vm, s32 v);
#pragma thumb on
extern "C" s32 ScriptVm_CallMain(ScriptVm *vm, s32 a, s32 b) {
    u16 sp;
    while ((sp = vm->top) < vm->program->mainLocalCount) {
        ScriptVm_PushVariant(vm, &kScriptNil);
    }
    ScriptVm_PushInt(vm, 0);
    ScriptVm_PushInt(vm, 0);
    ScriptVm_PushInt(vm, vm->state);
    if (vm->state != 0) {
        ScriptVm_PushInt(vm, (s32)(vm->ip - ((u32)vm->program + vm->program->codeOffset)));
        ScriptVm_PushInt(vm, vm->frameBase);
    }
    vm->state = 4;
    vm->frameBase = sp;
    /* the original goes through the member pointer data_0210bf7c */
    return ScriptVm_Execute(vm, (UnkVar_w15 *)a, b);
}
#pragma thumb reset
