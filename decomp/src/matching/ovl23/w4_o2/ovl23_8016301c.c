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

extern u16 D_800f9e40[];
void ovl23_8016301c(void) {
    u32 i;
    for (i = 0; i < 30; i++) {
        D_800f9e40[i] = (s16)D_800f9e40[i] / 6;
    }
}
