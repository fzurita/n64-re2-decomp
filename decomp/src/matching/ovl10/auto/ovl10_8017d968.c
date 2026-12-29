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

extern s32 ovl10_D_8017e8e0;
void ovl10_8017d968(void) {
    u16 temp_v0;
    void *temp_v1;

    temp_v1 = *(void **)((s32)&ovl10_D_8017e8e0);
    temp_v0 = (*(u16 *)((s8 *)(temp_v1) + (2))) + 1;
    (*(u16 *)((s8 *)(temp_v1) + (2))) = temp_v0;
    if ((s16) temp_v0 >= 0xB5) {
        (*(u16 *)((s8 *)(temp_v1) + (2))) = 0U;
        (*(s16 *)(temp_v1)) = 0;
    }
}
