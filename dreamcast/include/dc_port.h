/* Forced into every file of the Dreamcast build. */
#ifndef DC_PORT_H
#define DC_PORT_H

#ifndef __ASSEMBLER__
#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char dc_reg[0x2000];
extern unsigned char dc_shared[0x1000];
void dc_ge_write(unsigned long addr, unsigned long value);
#ifdef __cplusplus
}
#endif

/* DSREG(addr): the memory behind a former hardware register, 0x04000000-0x04001fff.
 * DSSHARED(addr): the former system area 0x02fff000-0x02ffffff (frame counter, boot type, ...). */
#define DSREG(a) ((unsigned long)&dc_reg[(a) & 0x1fff])
#define DSSHARED(a) ((unsigned long)&dc_shared[(a) & 0xfff])
/* DSGE(addr, value): write to a geometry engine command port, 0x04000400-0x040005ff. */
#define DSGE(a, v) dc_ge_write((a), (unsigned long)(v))
#endif

#endif /* DC_PORT_H */
