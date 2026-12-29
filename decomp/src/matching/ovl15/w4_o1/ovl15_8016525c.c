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
    u8 pad[0x19A86];
    s8 f19A86;
} S_800c76b0;

extern s32 func_80052bd0();
extern s32 func_80052d10();
extern s32 func_80059e00();
extern S_800c76b0 D_800c76b0;
extern s32 D_800e1134;

void ovl15_8016525c(s32 arg0) {
    s32 res;

    func_80052bd0(3, 0);
    func_80052d10(0xE, 0xD2, 0x28, 2);
    res = func_80059e00(arg0, 0);
    if (res & 1) {
        D_800c76b0.f19A86 = 4;
    }
    if (res & 2) {
        D_800e1134 = 0x03000000;
    }
}
