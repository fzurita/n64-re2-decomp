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

extern s32 func_8006b3dc(s32, s32, s32);

void func_8006b380(void) {
    s32 i = 0;
    s32 j;

    while (1) {
        if (i >= 5) {
            break;
        }
        j = 0;
        do {
            func_8006b3dc(i, j, 0);
            j++;
        } while (j < 3);
        i++;
    }
}
