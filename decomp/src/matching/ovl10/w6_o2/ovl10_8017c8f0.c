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
    u32 hi;
    u32 lo;
} Gfx;

typedef struct {
    u8 pad0[0x18208];
    Gfx *f18208;
    u8 pad1[0x19A3C - 0x1820C];
    u32 f19A3C;
} S_800c76b0;

extern void func_800428e0();
extern void func_80042d60();
extern void func_80042dac();
extern void func_800828ac();
extern void ovl10_8017d9a0();
extern S_800c76b0 D_800c76b0;
extern s16 D_800e9134;
extern Gfx *D_8010b6f8;
extern Gfx *ovl10_D_8017e754;
extern s32 ovl10_D_8017e8b4[];
extern void (*ovl10_D_8017e8d0[])();
extern u16 *ovl10_D_8017e8e0;
void ovl10_8017c8f0(void) {
    Gfx *g;

    ovl10_D_8017e754 = D_8010b6f8;
    func_800828ac(&ovl10_D_8017e8b4[0], &ovl10_D_8017e8b4[3]);
    func_800428e0(0xD0);
    func_80042d60(&D_800e9134);
    func_80042dac(&D_800e9134);
    if (D_800c76b0.f19A3C & 0x100) {
        ovl10_8017d9a0();
    }
    ovl10_D_8017e8d0[*ovl10_D_8017e8e0]();
    g = ovl10_D_8017e754++;
    g->hi = 0xDF000000;
    g->lo = 0;
    g = D_800c76b0.f18208++;
    g->hi = 0xDE000000;
    g->lo = (u32)D_8010b6f8;
}
