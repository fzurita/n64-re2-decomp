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

extern u16 func_800844cc(s16);
extern u16 D_80115120;

void func_8006e838(u32 arg0, u16 *arg1, s32 arg2) {
    u16 val;

    if (D_80115120 == 0) {
        switch (arg0) {
        case 0:
            *arg1 += arg2;
            break;
        case 1:
            *arg1 -= arg2;
            break;
        case 2:
            *arg1 = (s16)*arg1 * arg2;
            break;
        case 3:
            *arg1 = (s16)*arg1 / arg2;
            break;
        case 4:
            *arg1 = (s16)*arg1 % arg2;
            break;
        case 5:
            *arg1 |= arg2;
            break;
        case 6:
            *arg1 &= arg2;
            break;
        case 7:
            *arg1 ^= arg2;
            break;
        case 8:
            *arg1 = ~*arg1;
            break;
        case 9:
            *arg1 <<= arg2;
            break;
        case 10:
            *arg1 = (s32)*arg1 >> arg2;
            break;
        case 11:
            *arg1 = (s16)*arg1 >> arg2;
            break;
        }
    } else {
        val = func_800844cc((s16)*arg1);
        switch (arg0) {
        case 0:
            val += arg2;
            break;
        case 1:
            val -= arg2;
            break;
        case 2:
            val = (s16)val * arg2;
            break;
        case 3:
            val = (s16)val / arg2;
            break;
        case 4:
            val = (s16)val % arg2;
            break;
        case 5:
            val |= arg2;
            break;
        case 6:
            val &= arg2;
            break;
        case 7:
            val ^= arg2;
            break;
        case 8:
            val = ~*arg1;
            break;
        case 9:
            val <<= arg2;
            break;
        case 10:
            val = (s32)val >> arg2;
            break;
        case 11:
            val = (s16)val >> arg2;
            break;
        }
        *arg1 = func_800844cc((s16)val);
        D_80115120 = 0;
    }
}
