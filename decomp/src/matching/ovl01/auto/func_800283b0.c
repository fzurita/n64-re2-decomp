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

void func_800283b0(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (4)));
    if (temp_v0 != NULL) {
        (*(s32 (**)())((s8 *)(temp_v0) + (0x28)))();
    }
    (*(s32 **)((s8 *)(arg0) + (4))) = NULL;
    (*(s32 *)((s8 *)(arg0) + (0x10))) = 0;
}
