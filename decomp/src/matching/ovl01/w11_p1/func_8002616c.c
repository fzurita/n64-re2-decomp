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
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u8 pad0[0x10];
    Gfx gfx0[1];
    u8 pad18[0x181E8];
    Gfx *f18200;
    Gfx *f18204;
    Gfx *f18208;
    u8 pad1820C[2];
    u8 f1820E;
    u8 f1820F;
    u8 pad18210[0x182C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
} S_c76b0;

typedef struct {
    u8 pad0[0xF];
    u8 fF;
    s16 f10;
    u8 pad12[0xA];
    u8 f1C[0xB0];
    u8 fCC;
    u8 padCD;
    u8 fCE;
    u8 padCF;
    u16 fD0;
    u16 fD2;
} S_e9174;

extern void func_80004a50(void);
extern void func_800260d0(void);
extern void func_800271d4(void);
extern void func_800275c0(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_80043620(void);
extern Gfx *func_80046f98(Gfx *, void *);
extern void func_8004a7c8(s32, s32, s32, s32, void *);
extern void func_8004afbc(void);
extern void func_8004c9d4(void);
extern void func_8004ca84(void);
extern void func_8005280c(void);
extern void func_8006ba18(s32);
extern void func_8006bb0c(s32);
extern void func_8006bbbc(void);
extern void func_800788ac(s32);
extern void func_8008456c(void);
extern void func_800882d4(s32);
extern void func_80088334(s32);
extern s32 func_8008b028(void);

extern s32 D_800b6a90;
extern S_c76b0 D_800c76b0;
extern Gfx D_800d0fe0[];
extern Gfx D_800de460[];
extern s32 D_800e90e4;
extern s32 D_800e90e8;
extern s32 D_800e90ec;
extern s32 D_800e90f0;
extern s32 D_800e90f4;
extern s32 D_800e90f8;
extern s32 D_800e90fc;
extern S_e9174 D_800e9174;
extern u32 D_800e9194;
extern u8 D_800e9242;
extern u8 D_80112974[2];
extern u8 D_80131780;

void func_8002616c(void) {
    S_c76b0 *g = &D_800c76b0;
    S_e9174 *e = &D_800e9174;
    Gfx *p0 = g->gfx0;
    Gfx *p1;
    Gfx *p2;
    s32 n;

    n = g->f18200 - p0;
    if (D_800e90e8 < n) {
        D_800e90e8 = n;
    }
    p1 = D_800d0fe0;
    n = g->f18204 - p1;
    if (D_800e90ec < n) {
        D_800e90ec = n;
    }
    p2 = D_800de460;
    n = g->f18208 - p2;
    if (D_800e90f0 < n) {
        D_800e90f0 = n;
    }
    g->f18200 = p0;
    g->f18204 = p1;
    g->f18208 = p2;

    if (g->f19A3C & 0x1000) {
        func_800260d0();
        return;
    }
    if ((g->f19A3C & 0x40000000) && e->fF == 0 && D_80131780 == 0 &&
        !(g->f19A60 & 0x01000000) && !(g->f19A3C & 0x02202200) &&
        !(g->f19A5C & 0x00100010) && e->fCE != 0) {
        if (e->fCC < 2) {
            if (e->fCC == 0) {
                func_8004a7c8(135, 107, 0, 0x4000, &D_800b6a90);
            }
            e->fCC++;
            if (e->fCE != 0) {
                func_800788ac(0);
            } else {
                goto do_5280c;
            }
        } else {
            u16 old = e->fD0;
            u16 cur;
            e->fD2 = old;
            cur = ~((g->f1820E << 8) | g->f1820F);
            e->fD0 = cur;
            e->fD2 = cur & (old ^ cur);
            if (e->fD2 & 0x800) {
                func_800788ac(1);
                e->fCE = 0;
            }
            D_80112974[1] = 0;
            D_80112974[0] = 0;
            func_8006bb0c(0);
            func_8006bbbc();
            return;
        }
    } else {
        e->fCC = 0;
        if (D_800e9242 == 0) {
        do_5280c:
            func_8005280c();
        }
        D_800e9242 = 0;
    }

    func_8008456c();
    func_8004c9d4();
    D_800e90e4 = func_8008b028();
    func_8004ca84();

    if (D_800e90f8 != 0) {
        func_80088334(0);
        D_800e90fc = 0;
        D_800e90f4 = 0;
        D_800e90f8 = 0;
    } else if (D_800e90f4 != 0) {
        if (D_800e90fc >= 61) {
            func_800882d4(0);
            D_800e90fc = 0;
        }
        D_800e90f4 = 0;
    }
    D_800e90fc++;
    g->f19A5C &= ~0x00300000;
    if (D_800c76b0.f19A3C & 0x10000) {
        if (func_8002767c(0) != 0) {
            func_800275c0(0, 31, 0x08080800, 0);
            D_800e9194 = 0x08080810;
            func_8006ba18(0);
        }
        func_80043620();
        D_800c76b0.f18208 = func_80046f98(D_800c76b0.f18208, e->f1C);
        e->f10 -= 2;
        if (e->f10 < 0) {
            D_800c76b0.f19A3C &= ~0x10000;
            func_8006ba18(1);
        }
        func_800271d4();
    } else {
        func_8004afbc();
        func_800271d4();
        func_80004a50();
    }
}
