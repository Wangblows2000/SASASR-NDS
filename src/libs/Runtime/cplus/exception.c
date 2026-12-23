#include <nitro/types.h>
#include "libs/Runtime/cplus/exception.h"
#include "libs/Runtime/cplus/exception_frame.h"
#include "libs/Runtime/cplus/exception_support.h"

typedef struct UnkMatch_020ea028 UnkMatch_020ea028;
typedef struct UnkStruct_020e9f6c UnkStruct_020e9f6c;
typedef struct UnkStruct_020ea0a8 UnkStruct_020ea0a8;

struct UnkStruct_020e9f6c {
    UnkStruct_020e9f6c_A a;
    UnkStruct_020e9f6c_B b;
};

struct UnkStruct_020ea0a8 {
    UnkStruct_020ea0a8_A a;
    UnkStruct_020ea0a8_B b;
};

struct UnkMatch_020ea028 {
    s32 offset;
    s32 f4;
};

typedef void (*ExcDtor_Exception_UnwindStack)(u32 obj, s32 mode);

typedef void (*ExcDtor1)(u32 obj);

typedef void (*ExcDtor2)(u32 dst, u32 src);

#pragma thumb on
const u8 *Exception_DecodeSigned(const u8 *p, s32 *out) {
    s32 b0 = ((const s8 *)p)[0];
    u32 b1, b2;
    if (!(b0 & 1)) {
        *out = b0 >> 1;
        return p + 1;
    }
    b1 = p[1];
    if (!(b0 & 2)) {
        *out = ((b0 >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if (!(b0 & 4)) {
        *out = ((b0 >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    *out = ((b0 >> 3) << 24) | (b1 << 16) | (b2 << 8) | p[3];
    return p + 4;
}

const u8 *Exception_DecodeUnsigned(const u8 *p, u32 *out) {
    u32 b0 = p[0];
    u32 b1, b2;
    if (!(b0 & 1)) {
        *out = b0 >> 1;
        return p + 1;
    }
    b1 = p[1];
    if (!(b0 & 2)) {
        *out = ((b0 >> 2) << 8) | b1;
        return p + 2;
    }
    b2 = p[2];
    if (!(b0 & 4)) {
        *out = ((b0 >> 3) << 16) | (b1 << 8) | b2;
        return p + 3;
    }
    *out = ((b0 >> 3) << 24) | (b1 << 16) | (b2 << 8) | p[3];
    return p + 4;
}

ExceptionIndexEntry *Exception_FindIndexEntry(ExceptionIndexEntry *tab, int count, u32 addr) {
    int lo = 0;
    int hi = count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        ExceptionIndexEntry *e = &tab[mid];
        if (addr < e->start) {
            hi = mid - 1;
        } else if (addr <= e->start + (e->size & ~1)) {
            return e;
        } else {
            lo = mid + 1;
        }
    }
    return NULL;
}

void Exception_FindRecord(u32 pc, ExceptionContext *ctx) {
    u32 len;
    u32 size;
    u32 action;
    ExceptionIndexEntry *e;
    const u8 *p;
    u32 off;
    u32 pos;

    ctx->object = 0;
    ctx->dtor = 0;
    if (!__FindExceptionTable(ctx, pc)) {
        return;
    }
    e = Exception_FindIndexEntry((ExceptionIndexEntry *)ctx->active, (int)((u32)ctx->returnAddress - (u32)ctx->active) / 12, pc);
    if (e == NULL) {
        return;
    }
    ctx->object = (void *)((e->size & 1) ? (u32)&e->data : e->data);
    ctx->throwType = (const char *)e->start;
    off = pc - e->start;
    p = Exception_SkipFrameInfo((const u8 *)(*(volatile u32 *)&ctx->object));
    pos = 0;
    for (;;) {
        p = Exception_DecodeUnsigned(p, &len);
        if (len == 0) {
            return;
        }
        p = Exception_DecodeUnsigned(p, &size);
        p = Exception_DecodeUnsigned(p, &action);
        pos += len;
        if (off < pos) {
            return;
        }
        pos += size;
        if (off <= pos) {
            ctx->dtor = ctx->object + action;
            return;
        }
    }
}

s32 Exception_CurrentAction(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0x8);
    s32 v1 = t0;
    if (t0 != 0) {
        v1 = (0x1f & *(u8 *)v1);
    } else {
        v1 = 0;
    }
    return ((u32)(v1 << 0x18) >> 0x18);
}

u8 Exception_NextAction(UnkCtx_020e97bc *ctx)
{
    u32 v9c;
    u32 v98;
    u32 v94;
    u32 v90;
    u32 v8c;
    u32 v88;
    u32 v84;
    u32 v80;
    u32 v7c;
    u32 v78;
    u32 v74;
    u32 v70;
    u32 v6c;
    u32 v68;
    u32 v64;
    u32 v60;
    u32 v5c;
    u32 v58;
    u32 v54;
    u32 v50;
    u32 v4c;
    u32 v48;
    u32 v44;
    u32 v40;
    u32 v3c;
    u32 v38;
    u32 v34;
    volatile u32 v30;
    u32 v2c;
    u32 v28;
    u32 v24;
    u32 v20;
    u32 v1c;
    u32 v18;
    u32 v14;
    u32 v10;
    u32 v0c;
    u32 v08;
    u32 v04;
    u32 v;
    const u8 *p;
    u8 k;

    for (;;) {
        p = ctx->action;
        if (p == 0 || (*p & 0x80)) {
            Exception_FindRecord((u32)((void * (*)(void *, UnkCtx_020e97bc *))Exception_PopStackFrame)(ctx->sub, ctx), (ExceptionContext *)ctx);
            if (ctx->state == 0)
                return 0xff;
            Exception_ReadFrameInfo((ExceptionContext *)ctx->sub, (ExceptionContext *)ctx);
            if (ctx->action == 0)
                continue;
            goto done;
        }
        break;
    }

    switch (*p & 0x1f) {
    case 2:
        p = Exception_DecodeSigned(p + 1, &v9c);
        ctx->action = p + 4;
        break;
    case 3:
        p = Exception_DecodeSigned(p + 1, &v94);
        p = Exception_DecodeSigned(p, &v98);
        ctx->action = p + 4;
        break;
    case 4:
        p = Exception_DecodeSigned(p + 1, &v90);
        ctx->action = p + 4;
        break;
    case 5:
        p = Exception_DecodeSigned(p + 1, &v84);
        p = Exception_DecodeUnsigned(p, &v88);
        p = Exception_DecodeUnsigned(p, &v8c);
        ctx->action = p + 4;
        break;
    case 6:
        p = Exception_DecodeSigned(p + 1, &v7c);
        p = Exception_DecodeSigned(p, &v80);
        ctx->action = p + 4;
        break;
    case 7:
        p = Exception_DecodeSigned(p + 1, &v74);
        p = Exception_DecodeSigned(p, &v78);
        ctx->action = p + 4;
        break;
    case 8:
        p = Exception_DecodeSigned(p + 1, &v68);
        p = Exception_DecodeSigned(p, &v6c);
        p = Exception_DecodeSigned(p, &v70);
        ctx->action = p + 4;
        break;
    case 9:
        p = Exception_DecodeSigned(p + 1, &v58);
        p = Exception_DecodeSigned(p, &v5c);
        p = Exception_DecodeUnsigned(p, &v60);
        p = Exception_DecodeUnsigned(p, &v64);
        ctx->action = p + 4;
        break;
    case 10:
        p = Exception_DecodeSigned(p + 1, &v54);
        ctx->action = p + 4;
        break;
    case 11:
        p = Exception_DecodeSigned(p + 1, &v4c);
        p = Exception_DecodeSigned(p, &v50);
        ctx->action = p + 4;
        break;
    case 12:
        p = Exception_DecodeUnsigned(p + 5, &v44);
        p = Exception_DecodeSigned(p, &v48);
        ctx->action = p;
        break;
    case 13:
        p = Exception_DecodeSigned(p + 1, &v40);
        ctx->action = p;
        break;
    case 15:
        p = Exception_DecodeUnsigned(p + 1, &v34);
        p = Exception_DecodeUnsigned(p, &v38);
        p = Exception_DecodeSigned(p, &v3c);
        ctx->action = p + v34 * 4;
        break;
    case 16:
        p = Exception_DecodeSigned(p + 1, &v24);
        p = Exception_DecodeSigned(p, &v28);
        (void)&v30;
        p += 4;
        p = Exception_DecodeSigned(p, &v2c);
        ctx->action = p + 4;
        break;
    case 17:
        p = Exception_DecodeSigned(p + 1, &v14);
        p = Exception_DecodeSigned(p, &v1c);
        p += 1;
        p = Exception_DecodeSigned(p, &v18);
        p = Exception_DecodeSigned(p, &v20);
        ctx->action = p + 4;
        break;
    case 18:
        p = Exception_DecodeSigned(p + 1, &v08);
        p += 1;
        p = Exception_DecodeSigned(p, &v0c);
        p = Exception_DecodeUnsigned(p, &v10);
        ctx->action = p + 4;
        break;
    case 19:
        p = Exception_DecodeSigned(p + 1, &v04);
        ctx->action = p;
        break;
    default:
        return 0xff;
    }

done:
    while ((k = *ctx->action & 0x1f) == 1) {
        Exception_DecodeSigned(ctx->action + 1, &v);
        ctx->action += v;
    }
    return k;
}
#pragma thumb reset

#pragma optimization_level 3
void _ZSt9terminatev(void);

#define READ_U32(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
#define REG(r) (ctx->regs[r])
#define FRAME(T, o) (*(T *)(ctx->frame + (o)))

#pragma thumb on
/* An exception escaping from a cleanup action must terminate: the region ends
 * every basic block at a call, which the original code shows (no tail merging
 * across calls). The .exceptix entry this creates is not in the ROM. */
#pragma exceptions on

/* Reads an unaligned little-endian pointer; returns the byte after it. */
static inline const u8 *ReadPtr(const u8 *p, void **out) {
    *out = (void *)READ_U32(p);
    return p + 4;
}

/* Runs the cleanup actions of one frame until the action `target` is reached. */
void Exception_UnwindStack(ExcContext *ctx, ExcInfo *info, const u8 *target) {
    const u8 *p;
    u8 op;
#pragma exception_terminate

    for (;;) {
        p = (const u8 *)info->action;
        if (p == NULL) {
            Exception_FindRecord(((u32 (*)(ExcContext *, ExcInfo *))Exception_PopStackFrame)(ctx, info), (ExceptionContext *)info);
            if (info->info == 0) {
                _ZSt9terminatev();
            }
            Exception_ReadFrameInfo((ExceptionContext *)ctx, (ExceptionContext *)info);
            p = (const u8 *)info->action;
            if (p == NULL) {
                continue;
            }
        }
        op = *p;
        switch (op & 0x1f) {
        case 1: {
            s32 skip;
            Exception_DecodeSigned(p + 1, &skip);
            info->action += skip;
            break;
        }
        case 2: {
            s32 ofs;
            p = Exception_DecodeSigned(p + 1, &ofs);
            ((ExcDtor_Exception_UnwindStack)READ_U32(p))(ctx->frame + ofs, -1);
            info->action = (u32)(p + 4);
            break;
        }
        case 3: {
            s32 ofs;
            s32 cond;
            void *fn;
            u32 isReg = *p & 0x40;
            p = Exception_DecodeSigned(p + 1, &cond);
            p = Exception_DecodeSigned(p, &ofs);
            p = ReadPtr(p, &fn);
            if (isReg ? (u8)REG(cond) : FRAME(u8, cond)) {
                ((ExcDtor_Exception_UnwindStack)fn)(ctx->frame + ofs, -1);
            }
            info->action = (u32)p;
            break;
        }
        case 4: {
            s32 ptr;
            void *fn;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &ptr);
            p = ReadPtr(p, &fn);
            ((ExcDtor_Exception_UnwindStack)fn)(isReg ? REG(ptr) : FRAME(u32, ptr), -1);
            info->action = (u32)p;
            break;
        }
        case 5: {
            u32 size;
            u32 count;
            s32 ofs;
            void *fn;
            u32 obj;
            u32 n;
            p = Exception_DecodeSigned(p + 1, &ofs);
            p = Exception_DecodeUnsigned(p, &count);
            p = Exception_DecodeUnsigned(p, &size);
            p = ReadPtr(p, &fn);
            obj = ctx->frame + ofs + count * size;
            for (n = count; n != 0; n--) {
                obj -= size;
                ((ExcDtor_Exception_UnwindStack)fn)(obj, -1);
            }
            info->action = (u32)p;
            break;
        }
        case 6: {
            s32 ofs;
            s32 ptr;
            void *fn;
            u32 obj;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &ptr);
            p = Exception_DecodeSigned(p, &ofs);
            p = ReadPtr(p, &fn);
            obj = isReg ? REG(ptr) : FRAME(u32, ptr);
            ((ExcDtor_Exception_UnwindStack)fn)(obj + ofs, 0);
            info->action = (u32)p;
            break;
        }
        case 7: {
            s32 ofs;
            s32 ptr;
            void *fn;
            u32 obj;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &ptr);
            p = Exception_DecodeSigned(p, &ofs);
            p = ReadPtr(p, &fn);
            obj = isReg ? REG(ptr) : FRAME(u32, ptr);
            ((ExcDtor_Exception_UnwindStack)fn)(obj + ofs, -1);
            info->action = (u32)p;
            break;
        }
        case 8: {
            s32 ofs;
            s32 ptr;
            s32 cond;
            void *fn;
            u32 obj;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &cond);
            p = Exception_DecodeSigned(p, &ptr);
            p = Exception_DecodeSigned(p, &ofs);
            p = ReadPtr(p, &fn);
            if ((op & 0x40) ? (s16)REG(cond) : FRAME(s16, cond)) {
                obj = isReg ? REG(ptr) : FRAME(u32, ptr);
                ((ExcDtor_Exception_UnwindStack)fn)(obj + ofs, -1);
            }
            info->action = (u32)p;
            break;
        }
        case 9: {
            u32 size;
            u32 count;
            s32 ofs;
            s32 ptr;
            void *fn;
            u8 *obj;
            u32 n;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &ptr);
            p = Exception_DecodeSigned(p, &ofs);
            p = Exception_DecodeUnsigned(p, &count);
            p = Exception_DecodeUnsigned(p, &size);
            p = ReadPtr(p, &fn);
            if (isReg) {
                obj = (u8 *)REG(ptr) + ofs;
            } else {
                obj = FRAME(u8 *, ptr) + ofs;
            }
            obj += count * size;
            for (n = count; n != 0; n--) {
                obj -= size;
                ((ExcDtor_Exception_UnwindStack)fn)((u32)obj, -1);
            }
            info->action = (u32)p;
            break;
        }
        case 10: {
            s32 ptr;
            void *fn;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &ptr);
            p = ReadPtr(p, &fn);
            ((ExcDtor1)fn)(isReg ? REG(ptr) : FRAME(u32, ptr));
            info->action = (u32)p;
            break;
        }
        case 11: {
            s32 ptr;
            s32 cond;
            void *fn;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &cond);
            p = Exception_DecodeSigned(p, &ptr);
            p = ReadPtr(p, &fn);
            if ((op & 0x40) ? (u8)REG(cond) : FRAME(u8, cond)) {
                ((ExcDtor1)fn)(isReg ? REG(ptr) : FRAME(u32, ptr));
            }
            info->action = (u32)p;
            break;
        }
        case 12: {
            s32 ofs;
            u32 pc;
            if (target == p) {
                return;
            }
            p = Exception_DecodeUnsigned(p + 5, &pc);
            p = Exception_DecodeSigned(p, &ofs);
            info->action = (u32)p;
            break;
        }
        case 13: {
            s32 ofs;
            u32 *exc;
            p = Exception_DecodeSigned(p + 1, &ofs);
            exc = (u32 *)(ctx->frame + ofs);
            if (exc[2] != 0) {
                if (ctx->unk4 == exc[0]) {
                    ctx->unk8 = exc[2];
                } else {
                    ((ExcDtor_Exception_UnwindStack)exc[2])(exc[0], -1);
                }
            }
            info->action = (u32)p;
            break;
        }
        case 15: {
            s32 ofs;
            u32 pc;
            u32 count;
            if (target == p) {
                return;
            }
            p = Exception_DecodeUnsigned(p + 1, &count);
            p = Exception_DecodeUnsigned(p, &pc);
            p = Exception_DecodeSigned(p, &ofs);
            info->action = (u32)(p + count * 4);
            break;
        }
        case 16: {
            u8 *src;
            s32 srcOfs;
            s32 ofs;
            s32 ptr;
            void *fn;
            u32 obj;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &ptr);
            p = Exception_DecodeSigned(p, &ofs);
            p = ReadPtr(p, (void **)&src);
            p = Exception_DecodeSigned(p, &srcOfs);
            p = ReadPtr(p, &fn);
            obj = isReg ? REG(ptr) : FRAME(u32, ptr);
            ((ExcDtor2)fn)(obj + ofs, (u32)src + srcOfs);
            info->action = (u32)p;
            break;
        }
        case 17: {
            s32 srcOfs;
            s32 ofs;
            s32 srcPtr;
            s32 ptr;
            void *fn;
            u32 obj;
            u32 src;
            u32 srcReg;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &ptr);
            p = Exception_DecodeSigned(p, &ofs);
            srcReg = *p++ & 0x20;
            p = Exception_DecodeSigned(p, &srcPtr);
            p = Exception_DecodeSigned(p, &srcOfs);
            p = ReadPtr(p, &fn);
            obj = isReg ? REG(ptr) : FRAME(u32, ptr);
            src = srcReg ? REG(srcPtr) : FRAME(u32, srcPtr);
            ((ExcDtor2)fn)(obj + ofs, src + srcOfs);
            info->action = (u32)p;
            break;
        }
        case 18: {
            u32 size;
            s32 lenPtr;
            s32 ptr;
            void *fn;
            u32 lenReg;
            u32 obj;
            u32 len;
            u32 n;
            u32 isReg = *p & 0x20;
            p = Exception_DecodeSigned(p + 1, &ptr);
            lenReg = *p++ & 0x20;
            p = Exception_DecodeSigned(p, &lenPtr);
            p = Exception_DecodeUnsigned(p, &size);
            p = ReadPtr(p, &fn);
            obj = isReg ? REG(ptr) : FRAME(u32, ptr);
            len = lenReg ? REG(lenPtr) : FRAME(u32, lenPtr);
            obj += len;
            for (n = len / size; n != 0; n--) {
                obj -= size;
                ((ExcDtor_Exception_UnwindStack)fn)(obj, -1);
            }
            info->action = (u32)p;
            break;
        }
        case 19: {
            s32 ofs;
            p = Exception_DecodeSigned(p + 1, &ofs);
            info->action = (u32)p;
            break;
        }
        default:
            _ZSt9terminatev();
            break;
        }
        if (op & 0x80) {
            info->action = 0;
        }
    }
}

#pragma exceptions reset
#pragma thumb reset
#pragma optimization_level reset

#pragma thumb on
u32 *Exception_FindActiveCatch(UnkStruct_020e9f6c_B *out, UnkStruct_020e9f6c_A *in) {
    s32 off;
    UnkStruct_020e9f6c ctx;
    int state;
    u32 *e;

    ctx.a.f0 = in->f0;
    ctx.a.f4 = in->f4;
    ctx.a.f8 = in->f8;
    ctx.a.fc = in->fc;
    ctx.a.f10 = in->f10;
    ctx.a.f14 = in->f14;
    ctx.b.f0 = out->f0;
    ctx.b.f4 = out->f4;
    ctx.b.f8 = out->f8;
    ctx.b.fc = out->fc;
    ctx.b.f10 = out->f10;
    ctx.b.f14 = out->f14;
    ctx.b.f18 = out->f18;
    ctx.b.regs = out->regs;
    state = Exception_CurrentAction((u8 *)&ctx);
    for (;;) {
        switch (state) {
        case 1:
        case 14:
        default:
            return NULL;
        case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        case 9: case 10: case 11: case 12: case 15: case 16: case 17: case 18:
            state = Exception_NextAction((UnkCtx_020e97bc *)&ctx);
            break;
        case 13: {
            u8 *base;
            s32 o;
            Exception_DecodeSigned(ctx.a.f8 + 1, &off);
            base = ctx.b.f18;
            o = off;
            e = (u32 *)(base + o);
            out->f0 = e[1];
            out->f4 = *(u32 *)(base + o);
            out->f8 = 0;
            out->fc = e;
            return e;
        }
        }
    }
}

/* Unaligned little-endian word. */
static inline u32 ReadU32_020ea028(const u8 *p) {
    u32 v = p[3] << 24;
    v |= (p[0] | (p[1] << 8)) | (p[2] << 16);
    return v;
}

/* Exception specification test: TRUE if type a is in the list of f0 type pointers at fc. */
BOOL Exception_IsInSpecification(u32 a, ExceptionSpecification *s) {
    u8 *p;
    u32 i;
    for (i = 0, p = (u8 *)s->types; i < s->count; i++, p += 4) {
        UnkMatch_020ea028 m;
        if (__throw_catch_compare((const u8 *)a, (const u8 *)ReadU32_020ea028(p), (s32 *)&m)) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset

#pragma optimization_level 3
/* Unwinder context of the CodeWarrior ARM C++ exception runtime
 * (filled by __rethrow, walked by Exception_HandleThrow). */

/* Exception-table lookup result (see Exception_FindRecord). */

#pragma exceptions on
#pragma thumb on

void Exception_HandleUnexpected(ExceptionContext *ctx, ExceptionContext *info, ExceptionSpecification *spec, const u8 *p) {
#pragma exception_terminate
    ExceptionInfo *c;

    Exception_UnwindStack((ExcContext *)ctx, (ExcInfo *)info, p);
    c = (ExceptionInfo *)(ctx->frame + spec->catchInfoOffset);
    c->functionStart = (u32)ctx->object;
    c->record = ctx->throwType;
    c->action = (const u8 *)ctx->dtor;
    c->unk_14 = (u32)p;
    Exception_JumpToHandler(ctx, info, (u32)(info->throwType + spec->handlerOffset));
}

#pragma thumb reset
#pragma exceptions reset
#pragma optimization_level reset

#pragma thumb on
u8 *Exception_FindCatchBlock(UnkStruct_020ea0a8_B *out, UnkStruct_020ea0a8_A *in, void *act) {
    UnkStruct_020ea0a8 ctx;
    ExceptionIndexEntry act12;
    ExceptionSpecification spec;
    int state;

    ctx.a.f0 = in->f0;
    ctx.a.f4 = in->f4;
    ctx.a.f8 = in->f8;
    ctx.a.fc = in->fc;
    ctx.a.f10 = in->f10;
    ctx.a.f14 = in->f14;
    ctx.b.f0 = out->f0;
    ctx.b.f4 = out->f4;
    ctx.b.f8 = out->f8;
    ctx.b.fc = out->fc;
    ctx.b.f10 = out->f10;
    ctx.b.f14 = out->f14;
    ctx.b.f18 = out->f18;
    ctx.b.regs = out->regs;
    state = Exception_CurrentAction((u8 *)&ctx);
    for (;;) {
        switch (state) {
        case 12: {
            u8 *p = ctx.a.f8;
            act12.start = p[1] | (p[2] << 8) | (p[3] << 16) | (p[4] << 24);
            Exception_DecodeSigned(Exception_DecodeUnsigned(p + 5, &act12.size), &act12.data);
            if (!__throw_catch_compare((const u8 *)out->f0, (const u8 *)act12.start, act)) {
                break;
            }
            goto done;
        }
        case 15:
            spec.types = (const u8 *)Exception_DecodeSigned(Exception_DecodeUnsigned(Exception_DecodeUnsigned(ctx.a.f8 + 1, &spec.count), &spec.handlerOffset), (s32 *)&spec.catchInfoOffset);
            if (!Exception_IsInSpecification(out->f0, &spec)) {
                Exception_HandleUnexpected((ExceptionContext *)out, (ExceptionContext *)in, &spec, ctx.a.f8);
            }
            break;
        case 1:
        case 14:
        default:
            _ZSt9terminatev();
            goto done;
        case 0: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        case 9: case 10: case 11: case 13: case 16: case 17: case 18: case 19:
            break;
        }
        state = Exception_NextAction((UnkCtx_020e97bc *)&ctx);
    }
done:
    return ctx.a.f8;
}

void Exception_InitCatchInfo(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = (*(u32 *)((u8 *)p0 + 0x18) + (s32)p1);
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x18) + (s32)p1) = *(u32 *)((u8 *)p0 + 0x4);
    *(u32 *)((u8 *)t0 + 0x4) = *(u32 *)p0;
    *(u32 *)((u8 *)t0 + 0x8) = *(u32 *)((u8 *)p0 + 0x8);
    if (*(u8 *)*(u32 *)p0 == 0x2a) {
        *(u32 *)((u8 *)t0 + 0xc) = (t0 + 0x10);
        *(u32 *)((u8 *)t0 + 0x10) = (*(u32 *)*(u32 *)((u8 *)p0 + 0x4) + (s32)p2);
        return;
    }
    *(u32 *)((u8 *)t0 + 0xc) = (*(u32 *)((u8 *)p0 + 0x4) + (s32)p2);
}

#pragma thumb reset

/* Unwinder context of the CodeWarrior ARM C++ exception runtime
 * (filled by __rethrow, walked by Exception_HandleThrow). */

/* Exception-table lookup result (see Exception_FindRecord). */

#pragma thumb on

void Exception_HandleThrow(ExceptionContext *ctx) {
    ExceptionInfo info;
    ExceptionSpecification act;
    const u8 *p;
    u32 r;

    Exception_FindRecord(ctx->returnAddress, (ExceptionContext *)&info);
    if (info.record == 0) {
        _ZSt9terminatev();
    }
    Exception_ReadFrameInfo(ctx, (ExceptionContext *)&info);
    if (ctx->throwType != 0) {
        ctx->active = 0;
    } else {
        r = (u32)Exception_FindActiveCatch((UnkStruct_020e9f6c_B *)ctx, (UnkStruct_020e9f6c_A *)&info);
        ctx->active = (CatchInfo *)r;
        if (r == 0) {
            _ZSt9terminatev();
        }
    }
    p = Exception_FindCatchBlock((UnkStruct_020ea0a8_B *)ctx, (UnkStruct_020ea0a8_A *)&info, &act);
    act.handlerOffset = p[1] | (p[2] << 8) | (p[3] << 16) | (p[4] << 24);
    Exception_DecodeSigned(Exception_DecodeUnsigned(p + 5, &act.catchInfoOffset), (s32 *)&act.types);
    Exception_UnwindStack((ExcContext *)ctx, (ExcInfo *)&info, p);
    Exception_InitCatchInfo((u8 *)ctx, (s32)act.types, act.count);
    Exception_JumpToHandler(ctx, &info, info.functionStart + act.catchInfoOffset);
}

void __end__catch(u8 *p0) {
    s32 t0 = *(u32 *)p0;
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)p0 + 0x8);
        if (t1 != 0) {
            ((s32 (*)())t1)(t0, -1, t1);
        }
    }
}

#pragma thumb reset

