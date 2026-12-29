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
    u8 pad0[0x215F8];
    s16 f215F8;
    s16 f215FA;
} S_800c76b0;

typedef struct {
    u8 f0;
    s8 f1;
    u8 pad2[0x18];
    u8 f1A;
    u8 pad1B[0x3D];
    s16 f58;
    s16 f5A;
} S_8012bf98;

typedef struct {
    u8 pad0[6];
    u16 f6;
} S_80130cb4;

typedef struct {
    s16 x, y, w, h;
} RECT;

extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_800479c8(u32, void *, u32, s32);
extern void func_8004cd88(s32);
extern void func_80077adc(s32, s32);
extern void func_80090e10(void);
extern void func_8009109c(void);
extern u8 func_80091738(s32, s32);
extern void func_80097fd0(void);
extern u32 D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;
extern s32 D_8012f5a0;
extern u16 D_8012f8ec[];
extern S_80130cb4 D_80130cb4[];

void func_80091eb4(void) {
    S_8012bf98 *p = &D_8012bf98;
    RECT r;
    u32 idx;

    p->f0 = 1;
    p->f1 = 2;
    p->f1A = func_80091738(D_800c76b0.f215F8, D_800c76b0.f215FA);
    idx = D_8012f8ec[D_80130cb4[p->f1A].f6];
    func_800479c8((D_800c52dc + 0x44807) & ~7, &D_8012f5a0, idx, 1);
    r.x = 0x1C0;
    r.y = 0x100;
    r.w = 0x40;
    r.h = 0x100;
    p->f58 = 0;
    p->f5A = 0;
    func_80090e10();
    func_800274f8(0x200, -0x1800, 7, 1);
    do {
        func_8004cd88(1);
        func_80097fd0();
        func_8009109c();
    } while (func_8002767c(0) == 0);
    func_80077adc(0x04090000, 0);
}
