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
    u8 f0;
    u8 pad1[1];
    s16 f2;
    u8 pad4[8];
    s8 fC;
    u8 padD[0xB];
    s8 f18;
    u8 f19;
} Sub2B4;

typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[0x57];
    Sub2B4 f2B4;
} Work;

extern s32 func_80032e74(void *, s32, s32, s32);
extern void func_80033648(void *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl30_80162ea8(void *);
extern void ovl30_80164d9c(void *);
extern Work D_800e1130;

void ovl30_80163038(Work *arg0, s32 arg1, s32 arg2) {
    Work *p = &D_800e1130;
    Sub2B4 *s0 = &arg0->f2B4;
    s16 dir;
    s16 r;

    if (arg0->f6 == 0) {
        arg0->f6 = 1;
        arg0->f1E8 = ((arg0->f2B4.f0 + 1) << 24) + 0xF00;
        s0->f2 = func_80032e74(arg0, p->f28, p->f30, 0x40);
        dir = (s0->f2 > 0) ? 1 : -1;
        if (s0->f18 == dir) {
            if (++s0->f19 >= 3) {
                s0->f19 = 0;
                s0->f2 = -s0->f2;
            }
        }
        s0->f18 = dir;
        arg0->f1F4 = 32;
        s0->fC = 0;
        arg0->f25C &= ~1;
    }
    arg0->f66 += s0->f2;
    r = func_80032e74(arg0, p->f28, p->f30, 0x40);
    if (--arg0->f1F4 == 0 || r == 0 || arg0->f2B4.f2 == 0) {
        arg0->f5 = 2;
        *(u16 *)&arg0->f6 = 0;
        ovl30_80162ea8(arg0);
        ovl30_80164d9c(arg0);
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}
