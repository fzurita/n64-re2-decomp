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
    u8 pad0[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad8[0x18];
} Prim276a8;

typedef struct {
    u16 f0;
    u16 f2;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[4];
    Prim276a8 prim;
} Entry276a8;

typedef struct {
    u8 pad0[0x10];
    Entry276a8 entries[4];
    u8 padC0[8];
    u8 fC8;
    u8 fC9;
} S_e9174;

typedef struct {
    u8 pad0[0x18208];
    s32 f18208;
    u8 pad1820C[0x1830];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
} S_c76b0;

typedef struct {
    u8 pad0[0x208];
    s32 f208;
} S_df6b0;

typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[0x18];
} S_e909c;

extern void func_80043620(void);
extern s32 func_80046f98(s32, void *);
extern S_c76b0 D_800c76b0;
extern S_df6b0 D_800df6b0;
extern S_e909c D_800e909c[2];
extern S_e9174 D_800e9174;

void func_800276a8(void) {
    Entry276a8 *p = D_800e9174.entries;
    s32 i;
    s32 v;

    func_80043620();
    i = 4;
    do {
        if ((s16)p->f0 >= 0) {
            v = (s16)p->f0 >> 7;
            if (p->f4 == 1) {
                p->prim.r = p->f5 & v;
                p->prim.g = p->f6 & v;
                p->prim.b = p->f7 & v;
            } else {
                p->prim.b = 0;
                p->prim.g = 0;
                p->prim.r = 0;
            }
            p->prim.a = p->f0 >> 7;
            p->f0 += p->f2;
            if (p->prim.a != 0 && D_800e9174.fC8 != 5) {
                D_800df6b0.f208 = func_80046f98(D_800df6b0.f208, &p->prim);
            }
        }
        { s32 da = i, db = (s32)p; da ^= db; db ^= da; da ^= db; db ^= da; }
        p++;
    } while (--i > 0);
    if (D_800c76b0.f19A5C & 0x10) {
        if (D_800e9174.fC9 < 0xF0) {
            D_800e9174.fC9 += 0x10;
        }
    } else {
        if (D_800e9174.fC9 >= 0x10) {
            D_800e9174.fC9 -= 0x10;
        }
    }
    D_800e909c[1].f7 = D_800e9174.fC9;
    D_800e909c[0].f7 = D_800e9174.fC9;
    if (!(D_800c76b0.f19A3C & 0x4000) && D_800e9174.fC9 != 0) {
        D_800c76b0.f18208 = func_80046f98(D_800c76b0.f18208, &D_800e909c[0]);
        D_800c76b0.f18208 = func_80046f98(D_800c76b0.f18208, &D_800e909c[1]);
    }
}
