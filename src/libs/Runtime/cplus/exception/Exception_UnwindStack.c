// flags: -O3,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
// exception-table: not linked (the ROM has none, but this code only exists with exceptions on)
#include <nitro/types.h>
#include "w195/cw_except.h"

const u8 *Exception_DecodeSigned(const u8 *p, s32 *out);
const u8 *Exception_DecodeUnsigned(const u8 *p, u32 *out);
u32 Exception_PopStackFrame(ExcContext *ctx, ExcInfo *info);
void Exception_FindRecord(u32 pc, ExcInfo *info);
void _ZSt9terminatev(void);
void Exception_ReadFrameInfo(ExcContext *ctx, ExcInfo *info);

typedef void (*ExcDtor)(u32 obj, s32 mode);
typedef void (*ExcDtor1)(u32 obj);
typedef void (*ExcDtor2)(u32 dst, u32 src);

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
            Exception_FindRecord(Exception_PopStackFrame(ctx, info), info);
            if (info->info == 0) {
                _ZSt9terminatev();
            }
            Exception_ReadFrameInfo(ctx, info);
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
            ((ExcDtor)READ_U32(p))(ctx->frame + ofs, -1);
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
                ((ExcDtor)fn)(ctx->frame + ofs, -1);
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
            ((ExcDtor)fn)(isReg ? REG(ptr) : FRAME(u32, ptr), -1);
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
                ((ExcDtor)fn)(obj, -1);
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
            ((ExcDtor)fn)(obj + ofs, 0);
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
            ((ExcDtor)fn)(obj + ofs, -1);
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
                ((ExcDtor)fn)(obj + ofs, -1);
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
                ((ExcDtor)fn)((u32)obj, -1);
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
                    ((ExcDtor)exc[2])(exc[0], -1);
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
                ((ExcDtor)fn)(obj, -1);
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
