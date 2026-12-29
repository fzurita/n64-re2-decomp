typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u16 vx;
    u16 pad0;
    u16 vy;
    u16 pad1;
} Out5bea0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
} Tbl6;

typedef struct {
    u32 f00;
    u8 pad04[4];
    u8 f08[0x20];
    u16 f28;
    u16 f2A;
    u16 f2C;
    u8 pad2E[0xA];
    u8 f38[0x20];
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[0xB3];
    u8 f111;
    u8 f112;
    u8 pad113[9];
    s16 f11C;
    s16 f11E;
    u8 pad120[0x58];
} Part178;

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x5D];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x88];
    u8 *f234;
    u8 pad238[0x26];
    u16 f25E;
} Arg5bea0;

extern void func_80040e58(void *, void *);
extern void func_800424ec(void *, void *, void *);
extern void func_8004276c(void *, void *, void *);
extern u8 D_80110f14[];
extern Tbl6 D_80110f2c[];

void func_8005bea0(Arg5bea0 *arg0) {
    MATRIX mtx;
    SVECTOR sv;
    Out5bea0 out;
    u32 t;
    Part178 *part;
    Tbl6 *tbl;
    u8 *base;
    s16 *svptr;
    u8 f08;

    t = arg0->f1AA & 0xFFF;
    if (t != 0) {
        t = D_80110f14[t - 1];
        if (t != 0) {
            t--;
            part = (Part178 *)(arg0->f234 + D_80110f2c[t].f0 * 0x178);
            f08 = arg0->f08;
            if (f08 & 1) {
                part += 4;
            }
            if (f08 == 14 || f08 == 65) {
                part += 1;
            }
            svptr = &part->f58;
            tbl = &D_80110f2c[t];
            base = arg0->f234;
            part->f00 |= 0x41;
            part->f11C = (s8)tbl->f1;
            part->f111 = 1;
            part->f112 = 0;
            part->f11E = tbl->f3;
            part->f58 = 0;
            part->f5A = 0;
            part->f5C = 0;
            func_80040e58(svptr, part->f08);
            func_800424ec(base + 0x1060, part->f08, part->f38);
            part->f28 = arg0->f25E;
            sv.vx = 0;
            sv.vy = tbl->f4 + arg0->f66;
            sv.vz = 0;
            func_80040e58(&sv, &mtx);
            sv.vx = tbl->f2;
            sv.vy = 0;
            func_8004276c(&mtx, &sv, &out);
            part->f2A = out.vx;
            part->f2C = out.vy;
        }
    }
}
