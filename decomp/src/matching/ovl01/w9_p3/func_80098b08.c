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
    u8 pad0[0x204];
    s32 f204;
} S_800df6b0;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[0x49];
    u16 f4C;
    u16 f4E;
} S_8012bf98;

typedef struct {
    u8 raw[0x28];
} S_28;

extern void func_80043620(void);
extern s32 func_80043988(s32, void *, s32, s32);
extern void func_800478ac(void *, u16, u16);
extern void func_800478b8(void *, u16, u16);
extern u8 *D_800c52dc;
extern S_800df6b0 D_800df6b0;
extern S_8012bf98 D_8012bf98;

void func_80098b08(void) {
    S_28 *p;
    s32 i;

    func_80043620();
    p = (S_28 *)(D_800c52dc + 0x3F800);
    i = 2;
    do {
        u16 x;
        i--;
        if (D_8012bf98.f2 == i + 4) {
            func_800478ac(p, i * 16 + 16, 8);
        } else {
            func_800478ac(p, i * 16 + 24, 8);
        }
        x = D_8012bf98.f4C + (i * 186 + 19);
        func_800478b8(p, x - 10, D_8012bf98.f4E + 54);
        D_800df6b0.f204 = func_80043988(D_800df6b0.f204, p, 0, 0);
        p++;
    } while (i != 0);
}
