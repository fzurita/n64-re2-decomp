#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s32 m[8];
} MATRIX;

typedef struct {
    u32 f00;
    u8 pad04[0x24];
    SVECTOR f28;
    u8 pad30[8];
    u8 f38[0x14];
    VECTOR pos;
    u8 pad5C[0xB5];
    s8 f111;
    u8 pad112[0x66];
} Part11;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part11 *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x59];
    u16 f2B6;
} Work11;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80038e98(s32, s32, void *);
extern void func_80041320(s32, MATRIX *);
extern void func_80041454(s32, MATRIX *);
extern void func_80041588(s32, MATRIX *);
extern void func_800424ec(void *, MATRIX *, void *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 func_800667d4(VECTOR *, s32, s32, s32);
extern s16 func_80069f1c(VECTOR *, s32, s32, s32);
extern void func_80077d18(s32, Work11 *);
extern MATRIX D_800e9028;
extern SVECTOR ovl11_D_8016df6c;

void ovl11_8016d348(Work11 *arg0) {
    MATRIX mat;
    SVECTOR sv = ovl11_D_8016df6c;
    VECTOR old_pos;
    Part11 *base;
    Part11 *p;
    s16 floor_y;

    if (arg0->f2B6 & 0x180) {
        base = arg0->f234;
        p = &base[8];
        if (arg0->f2B6 & 0x80) {
            arg0->f25C = 1;
            base[8].f00 |= 0x8040;
            arg0->f2B6 = (arg0->f2B6 & ~0x80) | 0x100;
            mat = D_800e9028;
            func_80041454(arg0->f66 + 0x800, &mat);
            func_8004276c(&mat, &sv, &base[8].f28);
            p->f111 = 2;
        }
        mat = D_800e9028;
        func_80041588(0x80, &mat);
        func_80041320(0x40, &mat);
        func_800424ec(&base[8].f38, &mat, &base[8].f38);
        old_pos = base[8].pos;
        p->pos.vx += p->f28.vx;
        p->pos.vy += p->f28.vy;
        p->pos.vz += p->f28.vz;
        floor_y = func_80069f1c(&old_pos, 100, 0x2000, 1);
        if (func_800667d4(&base[8].pos, 100, 1 << (p->pos.vy / -1800), 0x2000) != 0) {
            base[8].pos = old_pos;
            floor_y = func_80069f1c(&base[8].pos, 100, 0x2000, 1);
            p->f28.vx *= -1;
            p->f28.vz *= -1;
            func_80037780(0x3E8, (func_80033604() & 0xFF) << 4, &base[8].f38, NULL);
            if (--p->f111 == -1) {
                arg0->f2B6 &= ~0x100;
                base[8].f00 = 0;
                func_80038e98(5, 3, &base[8].f38);
                return;
            }
            if (func_800667d4(&base[8].pos, 100, 1 << (p->pos.vy / -1800), 0x2000) != 0) {
                arg0->f2B6 &= ~0x100;
                base[8].f00 = 0;
                func_80038e98(5, 3, &base[8].f38);
                return;
            }
        }
        p->f28.vy += 50;
        if (floor_y - 200 < p->pos.vy) {
            p->pos.vy = floor_y - 200;
            p->f28.vx >>= 1;
            p->f28.vz >>= 1;
            p->f28.vy = -(p->f28.vy >> 2);
            old_pos.vz = 0;
            old_pos.vy = 0;
            old_pos.vx = 0;
            func_80037780(0x3E8, (func_80033604() & 0xFF) << 4, &p->f38, NULL);
            func_80077d18(7, arg0);
            if (--p->f111 == -1) {
                arg0->f2B6 &= ~0x100;
                p->f00 = 0;
                func_80038e98(5, 3, &p->f38);
            }
        }
    }
}
