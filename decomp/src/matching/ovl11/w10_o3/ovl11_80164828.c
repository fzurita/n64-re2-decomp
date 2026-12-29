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
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[0xE9];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x16E];
    u8 f19C22;
    u8 pad19C23[0xCC];
    u8 f19CEF;
} GlobalC76B0;

extern void func_80032e74(void *, s32, s32, s32);
extern s32 func_80032fac(void *, void *, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e1158;

void ovl11_80164828(Work *arg0) {
    u32 dist = arg0->f28C;

    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400);
    func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100);
    if (dist < 1300) {
        if (!(D_800c76b0.f19CEF & 0x80)) {
            if (arg0->f1A2 == D_800c76b0.f19C22) {
                if (!(arg0->f2B6 & 0x20) && func_80032fac(&arg0->f28, &D_800e1158, (s16)(arg0->f66 + 0x100), 0x100) == 0) {
                    arg0->f4 = 0x01010000;
                    D_800c76b0.f19CEF |= 0x80;
                }
                if (!(arg0->f2B6 & 0x40) && func_80032fac(&arg0->f28, &D_800e1158, (s16)(arg0->f66 - 0x100), 0x100) == 0) {
                    arg0->f4 = 0x01010000;
                    D_800c76b0.f19CEF |= 0x80;
                }
            }
        }
    }
}
