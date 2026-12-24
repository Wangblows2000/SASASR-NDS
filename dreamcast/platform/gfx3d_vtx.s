! Vertex loops for the compiled strips of gfx3d_dl.c. XMTRX holds the clip matrix (outputs x, y, w,
! z + w, see gfx3d.h). r4 points to a VtxRun:
!   0 parts  runs of vertices to draw: first DlVert, end; 0 behind the last   out: behind the current one
!   4 v      out: strip that needs clipping
!   8 d      in: first output line           out: end of the output
!  12 color  polygon alpha, or the table of finished colours
!  16 mask   outcode bits that need the clipping code (vtx_run_test only)
!  20 us, vs, zs   scales of s, t and 1/w
!  32 lim    left, right, top, bottom edge of the viewport
!  48 any, all, next   out: outcodes of that strip, or-ed and and-ed; vertex after it
!
! The last word of a DlVert has bit 28 set at the end of a strip. Below it is 0x00rrggbb, or an index
! into the colour table for the versions ending in _tab.
	.text
	.little

	.macro	ENTER
	mov.l	r8, @-r15
	mov.l	r9, @-r15
	mov.l	r10, @-r15
	mov.l	r11, @-r15
	mov	#28, r0
	mov.l	r12, @-r15
	mov.l	@r4, r12
	mov.l	@(8,r4), r5
	fmov.s	@(r0,r4), fr8
	mov	#20, r0
	mov.l	@(12,r4), r7
	fmov.s	@(r0,r4), fr6
	mov	#24, r0
	fmov.s	@(r0,r4), fr7
	mov	#-32, r11
	mov	#1, r10
	shll8	r11
	shll16	r11			! 0xe0000000: vertex
	shll16	r10
	shll8	r10
	shll2	r10
	shll2	r10			! 0x10000000: end of strip
	mov	#-1, r8
	shll8	r8
	shll16	r8
	not	r8, r8			! 0x00ffffff
	mov	#0, r9
	.endm

! --- everything is visible or outside of the picture without needing clipping ---
! One turn finishes a vertex and does the first half of the next: loads it, converts its texture
! coordinates and starts the transformation. The two kinds of registers take turns.
	.macro	TURN tab, x, y, w, u, v, nx, ny, nw, one, nu, nv, nvec
	mov.l	@r4+, r1
	pref	@r3
	.if \tab
	extu.w	r1, r0
	fmov.s	@r4+, \nx
	shll2	r0
	fmov.s	@r4+, \ny
	mov.l	@(r0,r7), r2
	mov	r10, r0
	and	r1, r0
	fmov.s	@r4+, \nw
	or	r11, r0
	fldi1	\one
	.else
	mov	r10, r0
	mov	r8, r2
	and	r1, r0
	fmov.s	@r4+, \nx
	and	r1, r2
	fmov.s	@r4+, \ny
	or	r11, r0
	fmov.s	@r4+, \nw
	or	r7, r2
	fldi1	\one
	.endif
	fmul	\w, \w
	movca.l	r0, @r5
	fmul	fr6, \u
	add	#32, r5
	fmul	fr7, \v
	mov.l	r9, @-r5
	fsrra	\w
	mov.l	r2, @-r5
	mov.w	@r4+, r3
	fmov.s	\v, @-r5
	fmul	\w, \x
	fmov.s	\u, @-r5
	fmul	\w, \y
	mov.w	@r4+, r2
	fmul	fr8, \w
	lds	r3, fpul
	mov	r4, r3
	float	fpul, \nu
	add	#32, r3
	lds	r2, fpul
	fmov.s	\w, @-r5
	float	fpul, \nv
	fmov.s	\y, @-r5
	cmp/hs	r6, r4
	ftrv	xmtrx, \nvec
	fmov.s	\x, @-r5
	.endm

	.macro	ALL name, tab
	.section .text.gfx3d\name, "ax"
	.globl	\name
	.align	5
\name:
	ENTER
	fmov.s	fr12, @-r15
	fmov.s	fr13, @-r15
	fmov.s	fr14, @-r15
	fmov.s	fr15, @-r15
	mov.l	r4, @-r15
4:	mov.l	@r12+, r4
	mov.l	@r12+, r6
	fmov.s	@r4+, fr0
	add	#16, r6			! the loop reads ahead
	fmov.s	@r4+, fr1
	fmov.s	@r4+, fr2
	fldi1	fr3
	mov.w	@r4+, r3
	mov.w	@r4+, r2
	lds	r3, fpul
	mov	r4, r3
	float	fpul, fr4
	add	#32, r3
	lds	r2, fpul
	float	fpul, fr5
	ftrv	xmtrx, fv0
	.align	2
1:	TURN	\tab, fr0, fr1, fr2, fr4, fr5, fr12, fr13, fr14, fr15, fr10, fr11, fv12
	bt/s	2f
	add	#28, r5
	TURN	\tab, fr12, fr13, fr14, fr10, fr11, fr0, fr1, fr2, fr3, fr4, fr5, fv0
	bf/s	1b
	add	#28, r5
2:	mov.l	@r12, r0
	tst	r0, r0
	bf	4b
	mov.l	@r15+, r4
	mov.l	r5, @(8,r4)
	fmov.s	@r15+, fr15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	fmov.s	@r15+, fr12
	mov.l	@r15+, r12
	mov.l	@r15+, r11
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	rts
	mov.l	@r15+, r8
	.endm

! --- drops strips that lie outside of one edge, stops at strips that may need clipping ---
! Outcode bits: 0x20 not in front of the near plane, 0x10 behind the far plane, 8 left, 4 right, 2 top,
! 1 bottom. Returns 0 at the end, 1 when it stopped.
	.macro	TEST name, tab
	.section .text.gfx3d\name, "ax"
	.globl	\name
	.align	5
\name:
	ENTER
	mov.l	r13, @-r15
	mov.l	r14, @-r15
	fmov.s	fr12, @-r15
	fmov.s	fr13, @-r15
	fmov.s	fr14, @-r15
	fldi0	fr14
	mov	#32, r3
	add	r4, r3
	fmov.s	@r3+, fr9
	fmov.s	@r3+, fr10
	fmov.s	@r3+, fr11
	fmov.s	@r3+, fr12
	mov.l	@(16,r4), r0
	mov.l	r0, @-r15		! 12: mask
	mov.l	r4, @-r15		! 8: the VtxRun
	mov.l	r12, @-r15		! 4: next of the parts
	mov.l	@r12+, r4
	mov.l	@r12+, r6
	mov.l	r12, @r15
	mov.l	r4, @-r15		! 0: start of the strip
	mov	r5, r14
	mov	#0, r12
	mov	#-1, r13
	bra	7f
	nop
	.align	2
! T is ready some cycles after a comparison, so they are spread over the calculation, and the next vertex is
! loaded and transformed while the last ones finish. r0, r2: s and t.
1:	lds	r0, fpul
	mov	r10, r0
	mov.l	@r4+, r1
	float	fpul, fr4
	mov	r4, r3
	lds	r2, fpul
	and	r1, r0
	or	r11, r0
	add	#28, r3
	float	fpul, fr5
	pref	@r3
	mov	#0, r3
	movca.l	r0, @r5
	add	#32, r5
	fcmp/gt	fr14, fr3		! not near: z > 0
	fmov	fr2, fr13
	.if \tab
	extu.w	r1, r0
	fadd	fr2, fr13
	shll2	r0
	fmul	fr2, fr2
	mov.l	@(r0,r7), r2
	.else
	mov	r8, r2
	fadd	fr2, fr13
	and	r1, r2
	fmul	fr2, fr2
	or	r7, r2
	.endif
	mov.l	r9, @-r5
	rotcl	r3
	fmul	fr6, fr4
	mov.l	r2, @-r5
	fcmp/gt	fr13, fr3		! far: z > 2 w
	fsrra	fr2
	fmul	fr7, fr5
	mov	#0x20, r0
	fmul	fr2, fr0
	rotcl	r3
	fmul	fr2, fr1
	fmov.s	fr5, @-r5
	fmul	fr8, fr2
	fmov.s	fr4, @-r5
	fcmp/gt	fr0, fr9		! left
	fmov.s	fr2, @-r5
	fmov.s	fr1, @-r5
	fmov.s	fr0, @-r5
	rotcl	r3
	fcmp/gt	fr10, fr0		! right
	fmov.s	@r4+, fr0
	add	#28, r5
	fldi1	fr3
	rotcl	r3
	fcmp/gt	fr1, fr11		! top
	rotcl	r3
	fcmp/gt	fr12, fr1		! bottom
	fmov.s	@r4+, fr1
	fmov.s	@r4+, fr2
	mov.w	@r4+, r2
	ftrv	xmtrx, fv0
	rotcl	r3
	xor	r0, r3
	mov	r2, r0
	mov.w	@r4+, r2
	tst	r10, r1
	or	r3, r12
	bt/s	1b
	and	r3, r13

	mov.l	@(12,r15), r3		! end of a strip
	tst	r3, r12
	bf	4f
	tst	r13, r13
	bt	3f
	mov	r14, r5
3:	mov	r4, r3
	add	#-16, r3		! where the next strip begins
	mov	#0, r12
	mov.l	r3, @r15
	mov	r5, r14
	cmp/hs	r6, r3
	bf/s	1b
	mov	#-1, r13
	mov.l	@(4,r15), r3		! next part
	mov.l	@r3+, r0
	tst	r0, r0
	bt	6f
	mov.l	@r3+, r6
	mov	r0, r4
	mov.l	r3, @(4,r15)
	mov.l	r4, @r15
7:	fmov.s	@r4+, fr0
	fmov.s	@r4+, fr1
	fmov.s	@r4+, fr2
	fldi1	fr3
	mov.w	@r4+, r0
	ftrv	xmtrx, fv0
	bra	1b
	mov.w	@r4+, r2
6:	bra	5f
	mov.l	@(8,r15), r3

4:	mov.l	@(8,r15), r3		! stop: give the strip to the caller
	mov	r14, r5
	add	#-16, r4
	mov.l	r4, @(56,r3)
	mov.l	r12, @(48,r3)
	mov.l	r13, @(52,r3)
	mov.l	@r15, r0
	mov.l	r0, @(4,r3)
	mov.l	@(4,r15), r0
	mov.l	r0, @r3
	mov	#1, r0
5:	mov.l	r5, @(8,r3)
	add	#16, r15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	fmov.s	@r15+, fr12
	mov.l	@r15+, r14
	mov.l	@r15+, r13
	mov.l	@r15+, r12
	mov.l	@r15+, r11
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	rts
	mov.l	@r15+, r8
	.endm

	ALL	_vtx_run_all, 0
	ALL	_vtx_run_all_tab, 1
	TEST	_vtx_run_test, 0
	TEST	_vtx_run_test_tab, 1

! --- transforms vertices for the code that assembles and clips polygons ---
! r4 points to a VtxGather: 0 v, 4 end, 8 d (OutVert), 12 e (VtxExtra: w, z + w, outcode, -), 16 argb (one
! colour per vertex), 20 us, vs, zs, 32 lim, 48 any (all outcodes or-ed). v, d, e and argb are moved on.
	.section .text.gfx3d_vtx_gather, "ax"
	.globl	_vtx_gather
	.align	5
_vtx_gather:
	mov.l	r8, @-r15
	mov.l	r9, @-r15
	mov.l	r10, @-r15
	mov.l	r11, @-r15
	fmov.s	fr12, @-r15
	fmov.s	fr13, @-r15
	fmov.s	fr14, @-r15
	fmov.s	fr15, @-r15
	mov	r4, r0
	mov.l	r4, @-r15
	mov.l	@(48,r4), r11
	add	#20, r0
	mov.l	@(4,r4), r8
	fmov.s	@r0+, fr6
	mov.l	@(8,r4), r5
	fmov.s	@r0+, fr7
	mov.l	@(12,r4), r6
	fmov.s	@r0+, fr8
	mov.l	@(16,r4), r7
	fmov.s	@r0+, fr9
	mov.l	@r4, r4
	fmov.s	@r0+, fr10
	fmov.s	@r0+, fr11
	fmov.s	@r0+, fr12
	mov	#-32, r0
	fldi0	fr15
	shll8	r0
	fmov.s	@r4+, fr0
	shll16	r0			! 0xe0000000: vertex
	fmov.s	@r4+, fr1
	add	#16, r8			! the loop reads ahead
	fmov.s	@r4+, fr2
	fldi1	fr3
	mov.w	@r4+, r3
	ftrv	xmtrx, fv0
	mov.w	@r4+, r2
	mov	#0, r9
	mov	#0x20, r10
	.align	2
! The first part of the next vertex is done while the comparisons of this one finish.
1:	lds	r3, fpul
	mov	#0, r1
	float	fpul, fr4
	add	#4, r4
	lds	r2, fpul
	mov	r4, r3
	movca.l	r0, @r5
	add	#28, r3
	float	fpul, fr5
	pref	@r3
	fcmp/gt	fr15, fr3		! not near: z > 0
	fmov	fr2, fr13		! w
	fmov	fr2, fr14
	add	#32, r5
	fmul	fr2, fr2
	mov.l	@r7+, r2
	fadd	fr13, fr14
	mov.l	r9, @-r5
	rotcl	r1
	fmul	fr6, fr4
	mov.l	r2, @-r5
	fsrra	fr2
	fcmp/gt	fr14, fr3		! far: z > 2 w
	add	#8, r6
	fmul	fr7, fr5
	fmul	fr2, fr0
	fmov.s	fr3, @-r6
	fmul	fr2, fr1
	fmov.s	fr13, @-r6
	rotcl	r1
	fmul	fr8, fr2
	fmov.s	fr5, @-r5
	fcmp/gt	fr0, fr9		! left
	fmov.s	fr4, @-r5
	fmov.s	fr2, @-r5
	fmov.s	fr1, @-r5
	rotcl	r1
	fcmp/gt	fr10, fr0		! right
	fmov.s	fr0, @-r5
	fmov.s	@r4+, fr0
	add	#28, r5
	rotcl	r1
	fcmp/gt	fr1, fr11		! top
	fldi1	fr3
	rotcl	r1
	fcmp/gt	fr12, fr1		! bottom
	fmov.s	@r4+, fr1
	fmov.s	@r4+, fr2
	mov.w	@r4+, r3
	ftrv	xmtrx, fv0
	rotcl	r1
	mov.w	@r4+, r2
	xor	r10, r1
	mov.l	r1, @(8,r6)
	or	r1, r11
	cmp/hs	r8, r4
	bf/s	1b
	add	#16, r6

	mov.l	@r15+, r3
	add	#-16, r4
	mov.l	r4, @r3
	mov.l	r5, @(8,r3)
	mov.l	r6, @(12,r3)
	mov.l	r7, @(16,r3)
	mov.l	r11, @(48,r3)
	fmov.s	@r15+, fr15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	fmov.s	@r15+, fr12
	mov.l	@r15+, r11
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	rts
	mov.l	@r15+, r8

! --- the same for vertices in another order: the last word of a DlVert is the place * 32. d and e stay ---
	.section .text.gfx3d_vtx_scatter, "ax"
	.globl	_vtx_scatter
	.align	5
_vtx_scatter:
	mov.l	r8, @-r15
	mov.l	r9, @-r15
	mov.l	r10, @-r15
	mov.l	r11, @-r15
	mov.l	r12, @-r15
	mov.l	r13, @-r15
	fmov.s	fr12, @-r15
	fmov.s	fr13, @-r15
	fmov.s	fr14, @-r15
	fmov.s	fr15, @-r15
	mov	r4, r0
	mov.l	r4, @-r15
	mov.l	@(48,r4), r11
	add	#20, r0
	mov.l	@(4,r4), r8
	fmov.s	@r0+, fr6
	mov.l	@(8,r4), r12
	fmov.s	@r0+, fr7
	mov.l	@(12,r4), r13
	fmov.s	@r0+, fr8
	mov.l	@(16,r4), r7
	fmov.s	@r0+, fr9
	mov.l	@r4, r4
	fmov.s	@r0+, fr10
	fmov.s	@r0+, fr11
	fmov.s	@r0+, fr12
	mov	#-32, r0
	fldi0	fr15
	shll8	r0
	fmov.s	@r4+, fr0
	shll16	r0			! 0xe0000000: vertex
	fmov.s	@r4+, fr1
	add	#16, r8			! the loop reads ahead
	fmov.s	@r4+, fr2
	fldi1	fr3
	mov.w	@r4+, r3
	ftrv	xmtrx, fv0
	mov.w	@r4+, r2
	mov	#0, r9
	mov	#0x20, r10
	.align	2
! The first part of the next vertex is done while the comparisons of this one finish.
1:	lds	r3, fpul
	mov	#0, r1
	float	fpul, fr4
	mov.l	@r4+, r5
	lds	r2, fpul
	mov	r4, r3
	mov	r5, r6
	add	r12, r5
	shlr	r6
	movca.l	r0, @r5
	add	#28, r3
	float	fpul, fr5
	add	r13, r6
	pref	@r3
	fcmp/gt	fr15, fr3		! not near: z > 0
	fmov	fr2, fr13		! w
	fmov	fr2, fr14
	add	#32, r5
	fmul	fr2, fr2
	mov.l	@r7+, r2
	fadd	fr13, fr14
	mov.l	r9, @-r5
	rotcl	r1
	fmul	fr6, fr4
	mov.l	r2, @-r5
	fsrra	fr2
	fcmp/gt	fr14, fr3		! far: z > 2 w
	add	#8, r6
	fmul	fr7, fr5
	fmul	fr2, fr0
	fmov.s	fr3, @-r6
	fmul	fr2, fr1
	fmov.s	fr13, @-r6
	rotcl	r1
	fmul	fr8, fr2
	fmov.s	fr5, @-r5
	fcmp/gt	fr0, fr9		! left
	fmov.s	fr4, @-r5
	fmov.s	fr2, @-r5
	fmov.s	fr1, @-r5
	rotcl	r1
	fcmp/gt	fr10, fr0		! right
	fmov.s	fr0, @-r5
	fmov.s	@r4+, fr0
	rotcl	r1
	fcmp/gt	fr1, fr11		! top
	fldi1	fr3
	rotcl	r1
	fcmp/gt	fr12, fr1		! bottom
	fmov.s	@r4+, fr1
	fmov.s	@r4+, fr2
	mov.w	@r4+, r3
	ftrv	xmtrx, fv0
	rotcl	r1
	mov.w	@r4+, r2
	xor	r10, r1
	mov.l	r1, @(8,r6)
	or	r1, r11
	cmp/hs	r8, r4
	bf	1b

	mov.l	@r15+, r3
	add	#-16, r4
	mov.l	r4, @r3
	mov.l	r7, @(16,r3)
	mov.l	r11, @(48,r3)
	fmov.s	@r15+, fr15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	fmov.s	@r15+, fr12
	mov.l	@r15+, r13
	mov.l	@r15+, r12
	mov.l	@r15+, r11
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	rts
	mov.l	@r15+, r8

! --- void light_run(u32 *out, const u32 *tags, u32 n, const LightRun *l): one light with highlight ---
! Finished colours for NORMAL parameters. LightRun: 0 vector of the light, 16 half vector (both in the
! space of the normals), 32 base colour less 0.5, 44 half of diffuse, 56 specular, 68 polygon alpha,
! 72 shininess table or 0. The table must begin with 0.
! The conversion to integer adds 1.5 * 2^23 (round to nearest; hence the 0.5): faster than FTRC and FPUL.
	.section .text.gfx3d_light_run, "ax"
	.globl	_light_run
	.align	5
_light_run:
	mov.l	r8, @-r15
	mov	#22, r8
	mov.l	r9, @-r15
	mov	#12, r9
	mov.l	r10, @-r15
	mov	#-1, r10
	mov.l	r11, @-r15
	shld	r8, r10			! 0xffc00000
	mov.l	r12, @-r15
	mov	#68, r0
	mov.l	@(r0,r7), r11
	mov	#0x4b, r0
	fmov.s	fr12, @-r15
	mov	#-1, r12
	fmov.s	fr13, @-r15
	extu.b	r12, r12
	fmov.s	fr14, @-r15
	shll8	r12			! 0xff00
	fmov.s	fr15, @-r15
	shll8	r0
	fmov.s	@r7+, fr4
	or	#0x40, r0
	fmov.s	@r7+, fr5
	shll16	r0
	fmov.s	@r7+, fr6
	add	#4, r7
	mov.l	r0, @-r15		! 1.5 * 2^23
	fldi0	fr7
	fmov.s	@r7+, fr8
	fldi0	fr11
	fmov.s	@r7+, fr9
	fmov.s	@r7+, fr10
	add	#4, r7
	.align	2
1:	mov.l	@r5+, r0
	mov	r7, r3
	fmov.s	@r3+, fr12		! base r, g, b
	mov	r0, r1
	fmov.s	@r3+, fr13
	mov	r0, r2
	fmov.s	@r3+, fr14
	shld	r8, r0
	lds	r0, fpul
	shld	r9, r1
	float	fpul, fr0
	and	r10, r1
	lds	r1, fpul
	shll2	r2
	float	fpul, fr1
	and	r10, r2
	lds	r2, fpul
	fldi0	fr3
	float	fpul, fr2
	fmov.s	@r3+, fr15		! diffuse
	fipr	fv0, fv4		! fr7: normal * light
	fipr	fv0, fv8		! fr11: normal * half
	fmov.s	@r3+, fr3
	fldi1	fr2
	fmov	fr7, fr0
	fabs	fr0
	fmov	fr11, fr1
	fadd	fr7, fr0		! twice the light, 0 behind the surface
	fabs	fr1
	fcmp/gt	fr2, fr7
	fmul	fr11, fr1		! square, with the sign
	fmac	fr0, fr15, fr12
	fmov.s	@r3+, fr15
	bt/s	6f
	fmac	fr0, fr3, fr13
	fadd	fr1, fr1
	fmac	fr0, fr15, fr14
7:	fmov.s	@r15, fr3
	fcmp/gt	fr2, fr1
	bt	5f
2:	fadd	fr3, fr12
	fadd	fr3, fr13
	fadd	fr3, fr14
	fmov.s	fr12, @-r15
	fmov.s	fr13, @-r15
	fmov.s	fr14, @-r15
	mov.l	@r15+, r2
	mov.l	@r15+, r1
	mov	r2, r3
	extu.w	r1, r1
	mov.l	@r15+, r0
	or	r1, r3
	or	r0, r3
	tst	r12, r3
	bf/s	4f
	shll8	r1
3:	extu.b	r2, r2
	shll16	r0
	or	r2, r1
	or	r11, r0
	dt	r6
	or	r1, r0
	mov.l	r0, @r4
	bf/s	1b
	add	#4, r4

	add	#4, r15
	fmov.s	@r15+, fr15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	fmov.s	@r15+, fr12
	mov.l	@r15+, r12
	mov.l	@r15+, r11
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	rts
	mov.l	@r15+, r8

! A component is over 255; green has been shifted.
4:	mov	#-1, r3
	extu.w	r0, r0
	extu.b	r3, r3
	extu.w	r2, r2
	cmp/hi	r3, r0
	bf	1f
	mov	r3, r0
1:	cmp/hi	r3, r2
	bf	1f
	mov	r3, r2
1:	cmp/hi	r12, r1
	bf	3b
	bra	3b
	mov	r12, r1

! Highlight: 2 s^2 - 1, at most 1, perhaps through the table.
5:	fsub	fr2, fr1
	mov.l	@(40,r7), r1
	fcmp/gt	fr2, fr1
	bf	1f
	fmov	fr2, fr1
1:	tst	r1, r1
	mova	8f, r0			! not in a delay slot: an illegal instruction there
	bt	1f
	fmov.s	@r0+, fr15		! 127
	fmul	fr15, fr1
	fmov.s	@r0, fr15		! 1 / 255
	ftrc	fr1, fpul
	sts	fpul, r0
	mov.b	@(r0,r1), r0
	extu.b	r0, r0
	lds	r0, fpul
	float	fpul, fr1
	fmul	fr15, fr1
1:	fmov	fr1, fr0
	fmov.s	@r3+, fr15
	fmac	fr0, fr15, fr12
	fmov.s	@r3+, fr15
	fmac	fr0, fr15, fr13
	fmov.s	@r3+, fr15
	bra	2b
	fmac	fr0, fr15, fr14

! Light over 1.
6:	mov	r7, r3
	fmov.s	@r3+, fr12
	fldi1	fr0
	fmov.s	@r3+, fr13
	fadd	fr0, fr0
	fmov.s	@r3+, fr14
	fmov.s	@r3+, fr15
	fmac	fr0, fr15, fr12
	fmov.s	@r3+, fr15
	fmac	fr0, fr15, fr13
	fmov.s	@r3+, fr15
	fmac	fr0, fr15, fr14
	bra	7b
	fadd	fr1, fr1
	.align	2
8:	.float	127.0
	.float	0.00392156862745098

! --- void light_table(u32 *out, const u32 *tags, u32 n, const LightRun *l) ---
! The same as light_run for many colours of a material with a shininess table. XMTRX has the columns half of
! diffuse, specular / 255 and base colour less 0.5; the rest is 0. Each round looks at one normal and, while the
! FPU works on it, packs the colour of the normal before. So there is one round more than normals: the first one
! writes out[-1], which gets its old value back, and the last one reads behind the tags for nothing.
	.section .text.gfx3d_light_table, "ax"
	.globl	_light_table
	.align	5
_light_table:
	mov.l	r8, @-r15
	mov	#22, r8
	mov.l	r9, @-r15
	mov	#12, r9
	mov.l	r10, @-r15
	mov	#-1, r10
	mov.l	r11, @-r15
	mov	#68, r0
	mov.l	r12, @-r15
	shld	r8, r10			! 0xffc00000
	mov.l	r13, @-r15
	mov	#-1, r12
	mov.l	r14, @-r15
	extu.b	r12, r12
	fmov.s	fr12, @-r15
	shll8	r12			! 0xff00
	fmov.s	fr13, @-r15
	add	#-4, r4
	fmov.s	fr14, @-r15
	add	#1, r6
	fmov.s	fr15, @-r15
	mov.l	r4, @-r15
	mov.l	@r4, r1
	mov.l	r1, @-r15
	mov.l	@(r0,r7), r11		! alpha
	mov	#0x4b, r0
	fmov.s	@r7+, fr4
	shll8	r0
	fmov.s	@r7+, fr5
	or	#0x40, r0
	fmov.s	@r7+, fr6
	shll16	r0
	mov.l	r0, @-r15		! 1.5 * 2^23
	add	#4, r7
	fmov.s	@r7+, fr8
	fldi0	fr7
	fmov.s	@r7+, fr9
	fldi0	fr11
	fmov.s	@r7+, fr10
	mov.l	@(28+16,r7), r7		! table
	fldi0	fr3
	mov.l	@r5+, r13
	fldi0	fr12
	fldi0	fr13
	fldi0	fr14
	fldi0	fr15
	.align	2
1:	mov	r13, r0
	shld	r8, r0
	mov	r13, r1
	lds	r0, fpul
	shld	r9, r1
	float	fpul, fr0
	and	r10, r1
	mov	r13, r2
	lds	r1, fpul
	shll2	r2
	float	fpul, fr1
	and	r10, r2
	lds	r2, fpul
	add	#-1, r6
	float	fpul, fr2
	mov.l	@r5+, r13
	fipr	fv0, fv4		! fr7: normal * light
	fipr	fv0, fv8		! fr11: normal * half
	fmov.s	@r15, fr2
	fadd	fr2, fr12		! the colour before, as an integer in the low bits
	fadd	fr2, fr13
	fmov	fr7, fr0
	fadd	fr2, fr14
	fabs	fr0
	fldi1	fr2
	fadd	fr7, fr0		! twice the light, 0 behind the surface
	fmov	fr11, fr1
	fabs	fr1
	fcmp/gt	fr2, fr7
	fmov.s	fr12, @-r15
	fmul	fr11, fr1		! square, with the sign
	fmov.s	fr13, @-r15
	fmov.s	fr14, @-r15
	mov.l	@r15+, r2
	bt	8f
7:	fadd	fr1, fr1
	mov.l	@r15+, r1
	mov	r2, r3
	mov.l	@r15+, r0
	extu.w	r1, r1
	fldi1	fr14
	or	r1, r3
	fmov	fr0, fr12
	fcmp/gt	fr2, fr1
	or	r0, r3
	bt/s	5f
	fsub	fr2, fr1
	fldi0	fr1
2:	fmov	fr1, fr13
	tst	r12, r3
	ftrv	xmtrx, fv12
	bf/s	4f
	shll8	r1
3:	extu.b	r2, r2
	shll16	r0
	or	r2, r1
	or	r11, r0
	tst	r6, r6
	or	r1, r0
	mov.l	r0, @r4
	bf/s	1b
	add	#4, r4

	add	#4, r15
	mov.l	@r15+, r1
	mov.l	@r15+, r4
	fmov.s	@r15+, fr15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	fmov.s	@r15+, fr12
	mov.l	@r15+, r14
	mov.l	@r15+, r13
	mov.l	@r15+, r12
	mov.l	@r15+, r11
	mov.l	@r15+, r10
	mov.l	@r15+, r9
	mov.l	@r15+, r8
	rts
	mov.l	r1, @r4

! Highlight, at most 1, through the table.
5:	fcmp/gt	fr2, fr1
	mov	#127, r14
	bf	6f
	fmov	fr2, fr1
6:	lds	r14, fpul
	float	fpul, fr2
	fmul	fr2, fr1
	ftrc	fr1, fpul
	sts	fpul, r14
	add	r7, r14
	mov.b	@r14, r14
	extu.b	r14, r14
	lds	r14, fpul
	bra	2b
	float	fpul, fr1

! Light over 1.
8:	fldi1	fr0
	bra	7b
	fadd	fr0, fr0

! A component is over 255; green has been shifted.
4:	mov	#-1, r3
	extu.w	r0, r0
	extu.b	r3, r3
	extu.w	r2, r2
	cmp/hi	r3, r0
	bf	5f
	mov	r3, r0
5:	cmp/hi	r3, r2
	bf	6f
	mov	r3, r2
6:	cmp/hi	r12, r1
	bf	3b
	bra	3b
	mov	r12, r1

! --- void light_vectors(float *out, const float *m, const float *v) ---
! Dot products of the first three rows of m with v[0..3] to out[0..2], and with v[4..7] to out[4..6].
	.section .text.gfx3d_light_vectors, "ax"
	.globl	_light_vectors
	.align	5
_light_vectors:
	fmov.s	@r6+, fr4
	mov	r4, r3
	fmov.s	@r6+, fr5
	add	#16, r3
	fmov.s	@r6+, fr6
	fldi0	fr7
	fmov.s	@r6+, fr8		! not used
	mov	#3, r7
	fmov.s	@r6+, fr8
	fmov.s	@r6+, fr9
	fmov.s	@r6+, fr10
	fldi0	fr11
1:	fmov.s	@r5+, fr0
	dt	r7
	fmov.s	@r5+, fr1
	fmov.s	@r5+, fr2
	fldi0	fr3
	add	#4, r5
	fipr	fv4, fv0
	fmov.s	fr3, @r4
	fldi0	fr3
	add	#4, r4
	fipr	fv8, fv0
	fmov.s	fr3, @r3
	bf/s	1b
	add	#4, r3
	fldi0	fr3
	fmov.s	fr3, @r4
	rts
	fmov.s	fr3, @r3

! --- u32 batch_sphere(const float *center, const float *limits) ---
! center: x, y, z, three words, radius. limits: left, right, top, bottom edge, then the lengths of the
! normals of the six planes (left, right, top, bottom, near, far) in vertex coordinates.
! 0: outside of the view volume, 1: completely inside, 2: not known.
	.section .text.gfx3d_batch_sphere, "ax"
	.globl	_batch_sphere
	.align	5
_batch_sphere:
	mov	r4, r2
	fmov.s	@r4+, fr0
	add	#24, r2
	fmov.s	@r4+, fr1
	fmov.s	@r4+, fr2
	fldi1	fr3
	fmov.s	fr12, @-r15
	fmov.s	@r2, fr4		! radius
	ftrv	xmtrx, fv0
	fmov.s	fr13, @-r15
	mov	#0, r1
	fmov.s	fr14, @-r15
	fldi0	fr14
	fmov.s	@r5+, fr5
	fmov.s	@r5+, fr6
	fmov.s	@r5+, fr7
	fmov.s	@r5+, fr8
	fmul	fr2, fr5
	fmov.s	@r5+, fr10
	fmul	fr2, fr6
	fmov.s	@r5+, fr11
	fmul	fr4, fr10
	fmov	fr0, fr9
	fmul	fr4, fr11
	fsub	fr5, fr9		! left
	fsub	fr0, fr6		! right
	fmul	fr2, fr7
	fmov	fr9, fr12
	fmul	fr2, fr8
	fmov	fr6, fr13
	fadd	fr10, fr12
	fadd	fr11, fr13
	fcmp/gt	fr12, fr14
	bt	8f
	fcmp/gt	fr13, fr14
	bt/s	8f
	fcmp/gt	fr10, fr9
	fmov	fr1, fr9
	rotcl	r1
	fcmp/gt	fr11, fr6
	fmov.s	@r5+, fr10
	fsub	fr7, fr9		! top
	rotcl	r1
	fmov.s	@r5+, fr11
	fmul	fr4, fr10
	fsub	fr1, fr8		! bottom
	fmul	fr4, fr11
	fmov	fr9, fr12
	fmov	fr8, fr13
	fadd	fr10, fr12
	fadd	fr11, fr13
	fcmp/gt	fr12, fr14
	bt	8f
	fcmp/gt	fr13, fr14
	bt/s	8f
	fcmp/gt	fr10, fr9
	fadd	fr2, fr2
	rotcl	r1
	fcmp/gt	fr11, fr8
	fmov.s	@r5+, fr10
	fsub	fr3, fr2		! far: 2 w - z
	rotcl	r1
	fmov.s	@r5+, fr11
	fmul	fr4, fr10
	fmul	fr4, fr11
	fmov	fr3, fr12
	fmov	fr2, fr13
	fadd	fr10, fr12
	fadd	fr11, fr13
	fcmp/gt	fr12, fr14
	bt	8f
	fcmp/gt	fr13, fr14
	bt/s	8f
	fcmp/gt	fr10, fr3
	rotcl	r1
	fcmp/gt	fr11, fr2
	rotcl	r1
	mov	r1, r0
	cmp/eq	#0x3f, r0
	bt/s	9f
	mov	#1, r0
	bra	9f
	mov	#2, r0
8:	mov	#0, r0
9:	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	rts
	fmov.s	@r15+, fr12

! --- int batch_box(const float *box, const float *planes, float *low) ---
! box: center, extent. planes: seven times plane and absolute normal (4 words each). Smallest distances
! of the box from each plane go to low; returns 0 when it is behind one of them.
	.section .text.gfx3d_batch_box, "ax"
	.globl	_batch_box
	.align	5
_batch_box:
	fmov.s	@r4+, fr0
	mov	#7, r7
	fmov.s	@r4+, fr1
	fmov.s	@r4+, fr2
	fldi1	fr3
	fmov.s	@r4+, fr4
	fmov.s	@r4+, fr5
	fmov.s	@r4+, fr6
	fldi0	fr7
	fmov.s	fr12, @-r15
	fmov.s	fr13, @-r15
	fmov.s	fr14, @-r15
	fmov.s	fr15, @-r15
1:	fmov.s	@r5+, fr8
	fmov.s	@r5+, fr9
	fmov.s	@r5+, fr10
	fmov.s	@r5+, fr11
	fmov.s	@r5+, fr12
	fipr	fv0, fv8
	fmov.s	@r5+, fr13
	fmov.s	@r5+, fr14
	fmov.s	@r5+, fr15
	fipr	fv4, fv12
	dt	r7
	fmov	fr11, fr8
	fsub	fr15, fr11
	fadd	fr15, fr8
	fmov.s	fr11, @r6
	movt	r0
	fcmp/gt	fr8, fr7
	bt/s	8f
	add	#4, r6
	tst	r0, r0
	bt	1b
	bra	9f
	mov	#1, r0
8:	mov	#0, r0
9:	fmov.s	@r15+, fr15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	rts
	fmov.s	@r15+, fr12

! --- void mtx_mul(float *d, const float *a, const float *b) ---
! d = a * b for row vectors: each row of a goes through b. XMTRX holds b afterwards. The matrices are
! aligned to 8 bytes; all of a and b is read before d is written.
	.macro	PRODUCT
	fmov.s	fr12, @-r15		! the stack is only aligned to 4 bytes
	fmov.s	fr13, @-r15
	fmov.s	fr14, @-r15
	fmov.s	fr15, @-r15
	fschg
	fmov	@r6+, xd0
	fmov	@r6+, xd2
	fmov	@r6+, xd4
	fmov	@r6+, xd6
	fmov	@r6+, xd8
	pref	@r5
	fmov	@r6+, xd10
	fmov	@r6+, xd12
	fmov	@r6+, xd14
	fmov	@r5+, dr0
	fmov	@r5+, dr2
	fmov	@r5+, dr4
	fmov	@r5+, dr6
	ftrv	xmtrx, fv0
	fmov	@r5+, dr8
	fmov	@r5+, dr10
	ftrv	xmtrx, fv4
	fmov	@r5+, dr12
	fmov	@r5+, dr14
	ftrv	xmtrx, fv8
	add	#64, r4
	ftrv	xmtrx, fv12
	.endm

	.section .text.gfx3d_mtx_mul, "ax"
	.globl	_mtx_mul
	.align	5
_mtx_mul:
	PRODUCT
	fmov	dr14, @-r4
	fmov	dr12, @-r4
	fmov	dr10, @-r4
	fmov	dr8, @-r4
	fmov	dr6, @-r4
	fmov	dr4, @-r4
	fmov	dr2, @-r4
	fmov	dr0, @-r4
	fschg
	fmov.s	@r15+, fr15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	rts
	fmov.s	@r15+, fr12

! --- void clip_matrix(float *d, const float *pos, const float *view) ---
! d = pos * view for vertices in 1/4096 units: the first three rows are scaled. XMTRX holds d afterwards.
	.section .text.gfx3d_clip_matrix, "ax"
	.globl	_clip_matrix
	.align	5
_clip_matrix:
	PRODUCT
	mov	#0x39, r0
	shll8	r0
	or	#0x80, r0
	shll16	r0			! 1 / 4096
	fmov	dr14, @-r4
	lds	r0, fpul
	fmov	dr12, @-r4
	fschg
	fsts	fpul, fr12
	fmul	fr12, fr0
	fmul	fr12, fr1
	fmul	fr12, fr2
	fmul	fr12, fr3
	fmul	fr12, fr4
	fmul	fr12, fr5
	fmul	fr12, fr6
	fmul	fr12, fr7
	fmul	fr12, fr8
	fmul	fr12, fr9
	fmul	fr12, fr10
	fmul	fr12, fr11
	fschg
	fmov	@r4, dr12
	nop
	fmov	dr10, @-r4
	fmov	dr8, @-r4
	fmov	dr6, @-r4
	fmov	dr4, @-r4
	fmov	dr2, @-r4
	fmov	dr0, @-r4
	frchg
	fschg
	fmov.s	@r15+, fr15
	fmov.s	@r15+, fr14
	fmov.s	@r15+, fr13
	rts
	fmov.s	@r15+, fr12

! --- void mtx_use(const float *m) --- XMTRX = m
	.section .text.gfx3d_mtx_use, "ax"
	.globl	_mtx_use
	.align	5
_mtx_use:
	fschg
	fmov	@r4+, xd0
	fmov	@r4+, xd2
	fmov	@r4+, xd4
	fmov	@r4+, xd6
	pref	@r4
	fmov	@r4+, xd8
	fmov	@r4+, xd10
	fmov	@r4+, xd12
	fmov	@r4+, xd14
	rts
	fschg

! --- void vtx_front(FrontJob *j) ---
! Leaves out the strips whose triangles all face away. r4: 0 the eye (x, y, z, 1), 16 parts to write (as in the
! VtxRun), 20 first vertex, 24 faces: offset of the planes, then for each piece the number of its planes and its
! size in bytes, all 16 bits, 0 at the end. A piece is visible when the eye is in front of one of its planes.
	.section .text.gfx3d_vtx_front, "ax"
	.globl	_vtx_front
	.align	5
_vtx_front:
	mov.l	r8, @-r15
	mov.l	@(24,r4), r1
	fldi0	fr8
	mov.l	@(16,r4), r6
	fschg
	mov.l	@(20,r4), r7
	fmov	@r4+, dr4
	add	#-8, r6
	fmov	@r4, dr6
	mov	#0, r3			! end of the last part
	mov.w	@r1+, r4
	add	r1, r4			! planes
	mov	r4, r8
	mov.w	@r1+, r0
	add	#32, r8			! read ahead
	pref	@r4
	.align	2
1:	fmov	@r4+, dr0
	mov.w	@r1+, r2
	fmov	@r4+, dr2
	mov	r0, r5
	fipr	fv4, fv0
	add	r7, r2			! end of the piece
	mov.w	@r1+, r0
	add	#-1, r5			! planes left
	pref	@r8
	add	#16, r8
	tst	r5, r5
	fcmp/gt	fr8, fr3
	bf/s	3f
	tst	r5, r5
2:	shll2	r5			! visible: longer part or a new one
	cmp/eq	r3, r7
	shll2	r5
	mov	r2, r3
	add	r5, r8
	bt/s	4f
	add	r5, r4
	add	#8, r6
	mov.l	r7, @r6
4:	mov.l	r2, @(4,r6)
	tst	r0, r0
	bf/s	1b
	mov	r2, r7
	bra	6f
	add	#8, r6

3:	bf	5f
	tst	r0, r0			! faces away
	bf/s	1b
	mov	r2, r7
	bra	6f
	add	#8, r6

5:	fmov	@r4+, dr0		! the next plane
	add	#-1, r5
	fmov	@r4+, dr2
	fipr	fv4, fv0
	pref	@r8
	add	#16, r8
	fcmp/gt	fr8, fr3
	bf/s	3b
	tst	r5, r5
	bra	2b
	nop

6:	fschg
	mov.l	r0, @r6
	rts
	mov.l	@r15+, r8
