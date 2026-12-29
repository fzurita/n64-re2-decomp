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
    u8 pad0[0x20F5A];
    u8 f20F5A;
    s8 f20F5B;
} S_800c76b0;

extern void func_80053260(s32, s32, s32, s32);
extern s32 func_80053844(s32, s32, s32, s32);
extern void func_80077adc(s32, s32);
extern S_800c76b0 D_800c76b0;

s32 func_8005360c(void) {
    switch (D_800c76b0.f20F5A) {
    case 1:
        func_80077adc(0x02060000, 0);
    case 5:
        D_800c76b0.f20F5B = 0;
        D_800c76b0.f20F5A = 5;
        if (func_80053844(0x30, 0x8E, 0xF7, 0x57) != 0) {
            return 1;
        }
        func_80053260(1, 0xF7, 0x57, 0x80);
        break;
    case 2:
        func_80077adc(0x02070000, 0);
    case 6:
        func_80053260(0, 0, 0, 0x80);
        D_800c76b0.f20F5B = 1;
        D_800c76b0.f20F5A = 6;
        if (func_80053844(0x30, 0x8E, 0xF7, 0x57) != 0) {
            return 1;
        }
        break;
    case 3:
        func_80077adc(0x02060000, 0);
    case 7:
        D_800c76b0.f20F5B = 0;
        D_800c76b0.f20F5A = 7;
        if (func_80053844(0x10, 0x15, 0xF0, 0x78) != 0) {
            return 1;
        }
        break;
    case 4:
        func_80077adc(0x02070000, 0);
    case 8:
        D_800c76b0.f20F5B = 1;
        D_800c76b0.f20F5A = 8;
        if (func_80053844(0x10, 0x15, 0xF0, 0x78) != 0) {
            return 1;
        }
        break;
    }
    D_800c76b0.f20F5A = 0;
    return 0;
}
