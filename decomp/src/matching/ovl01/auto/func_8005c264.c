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

void func_8005c264(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1D60;
    (*(s16 *)((s8 *)(temp_v0) + (0x11C))) = 0;
    (*(s8 *)((s8 *)(temp_v0) + (0x112))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x11E))) = 0;
}
