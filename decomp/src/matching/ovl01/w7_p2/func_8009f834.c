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

extern void func_8000cb60(void *, s32, s32);
extern s32 D_801344dc;
extern volatile u32 D_801344f4;

void func_8009f834(void) {
    switch (D_801344f4) {
    case 1:
        func_8000cb60(&D_801344dc, 0, 0);
        D_801344f4 = 0;
        break;
    case 2:
        D_801344f4 = 0;
        break;
    case 4:
        D_801344f4 = 0;
        break;
    }
}
