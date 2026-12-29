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

void func_800878fc(void *arg0, void *arg1, s32 arg2) {
    if (arg2 < (*(s16 *)((s8 *)(arg0) + (0x5E)))) {
        (*(s32 *)((s8 *)(arg1) + (0xA8))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x40))) + (arg2 * (*(s16 *)((s8 *)(arg0) + (0x5C))) * 4));
        (*(s32 *)((s8 *)(arg1) + (0xAC))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x44))) + (arg2 * (*(s16 *)((s8 *)(arg0) + (0x5C))) * 4));
    }
}
