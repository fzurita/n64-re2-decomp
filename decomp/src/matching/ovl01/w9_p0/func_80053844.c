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
    u8 pad0[0x20F5B];
    u8 f20F5B;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x2DC];
    u8 f2DC;
} SubD940;

extern void func_800537a4(s32, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern SubD940 *D_8010d940;

s32 func_80053844(s32 arg0, s32 arg1, u32 arg2, u32 arg3) {
    SubD940 *s = D_8010d940;

    switch (D_800c76b0.f20F5B) {
    case 0:
        if (s->f2DC < 13U) {
            func_800537a4(arg0, arg1, arg0 + s->f2DC * (arg2 / 12U), arg1 + s->f2DC * (arg3 / 12U));
            s->f2DC++;
            return 1;
        }
        s->f2DC = 0;
        D_800c76b0.f20F5B = 0;
        return 0;
    case 1:
        if (s->f2DC >= 13U) {
            s->f2DC = 0;
            D_800c76b0.f20F5B = 0;
            return 0;
        }
        func_800537a4(arg0, arg1, (arg0 + arg2) - ((u32)(s->f2DC * arg2) / 12U), (arg1 + arg3) - ((u32)(s->f2DC * arg3) / 12U));
        s->f2DC++;
        return 1;
    }
}
