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
    u8 pad00[0x178];
} Part178;

typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x1AE];
    s16 f1E2;
    u8 pad1E4[0x50];
    Part178 *f234;
} Work;

typedef struct {
    u8 pad00[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
} GState;

extern s16 func_80032d14(s16, s16, s16, s16);
extern u8 func_80033604(void);
extern void func_80035b84(Work *);
extern void ovl13_80164af0(Part178 *, s32);
extern void ovl13_80164b50(Part178 *, s32);
extern void ovl13_80165c58(Work *, s32, s32);
extern void ovl13_80166100(Work *);
extern void ovl13_801661d8(Work *, s32);
extern GState D_800c76b0;

void ovl13_80164890(Work *arg0) {
    s32 pad[2];
    s32 ang;
    u32 r;

    arg0->f1E2 = 0;
    ang = func_80032d14(D_800c76b0.f19AAA, D_800c76b0.f19AB2, arg0->f2A, arg0->f32);
    r = func_80033604();
    ovl13_80164af0(&arg0->f234[0], ang);
    if (r & 1) {
        ovl13_80164af0(&arg0->f234[1], ang);
        ovl13_80164af0(&arg0->f234[2], ang);
    } else {
        ovl13_80164b50(&arg0->f234[1], ang);
        ovl13_80164b50(&arg0->f234[2], ang);
    }
    if (r & 2) {
        ovl13_80164af0(&arg0->f234[3], ang);
        ovl13_80164af0(&arg0->f234[4], ang);
        ovl13_80164af0(&arg0->f234[5], ang);
    } else {
        ovl13_80164b50(&arg0->f234[3], ang);
        ovl13_80164b50(&arg0->f234[4], ang);
        ovl13_80164b50(&arg0->f234[5], ang);
    }
    if (r & 4) {
        ovl13_80164af0(&arg0->f234[6], ang);
        ovl13_80164af0(&arg0->f234[7], ang);
        ovl13_80164af0(&arg0->f234[8], ang);
    } else {
        ovl13_80164b50(&arg0->f234[6], ang);
        ovl13_80164b50(&arg0->f234[7], ang);
        ovl13_80164b50(&arg0->f234[8], ang);
    }
    ovl13_80164af0(&arg0->f234[9], ang);
    ovl13_80164af0(&arg0->f234[10], ang);
    if (r & 8) {
        ovl13_80164af0(&arg0->f234[11], ang);
    } else {
        ovl13_80164b50(&arg0->f234[11], ang);
    }
    if (r & 0x10) {
        ovl13_80164af0(&arg0->f234[12], ang);
    } else {
        ovl13_80164b50(&arg0->f234[12], ang);
    }
    ovl13_80166100(arg0);
    ovl13_80166100(arg0);
    ovl13_80166100(arg0);
    ovl13_801661d8(arg0, (func_80033604() & 3) | 8);
    func_80035b84(arg0);
    ovl13_80165c58(arg0, 7, 1);
}
