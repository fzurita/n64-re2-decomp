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
    u8 pad0[6];
    s16 f6;
} Sub2B4;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x27];
    s16 f2E;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0xCC];
    s16 f134;
    u8 pad136[4];
    s16 f13A;
    u8 pad13C[0xA4];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0xE];
    s16 f1F4;
    u8 pad1F6[0xBE];
    Sub2B4 f2B4;
} Work;

typedef struct {
    u8 pad0[0x19C2A];
    u16 f19C2A;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern u32 func_80033604(void);
extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl36_8016296c(Work *arg0, s32 arg1, s32 arg2) {
    Sub2B4 *s1 = &arg0->f2B4;

    if (arg0->f6 == 0) {
        arg0->f6 = 1;
        arg0->f1E0 = 2;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        s1->f6 = (func_80033604() & 1) ? 2 : -2;
        arg0->f1F4 = 0x1000;
    }
    arg0->f66 += s1->f6;
    func_80032b5c(arg0, 0);
    func_80089d54(arg0, arg1, arg2, 0x80);
    arg0->f1F4 -= 2;
    if (arg0->f1F4 < 0) {
        s1->f6 *= -1;
        arg0->f1F4 = 0x1000;
    }
    if (D_800c76b0.f19C2A == 0x11) {
        arg0->f134 = arg0->f2E;
        arg0->f13A = -arg0->f2E;
    } else {
        arg0->f134 = -200;
        arg0->f13A = 200;
    }
}
