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

s32 func_80071d9c(void *arg0) {
    u8 temp_v1;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_v1 = (*(u8 *)((s8 *)(temp_a1) + (1)));
    switch (temp_v1) {                              
    case 0:
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x270))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (2)));
        break;
    case 1:
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x272))) = (u16) (*(u16 *)((s8 *)(temp_a1) + (2)));
        break;
    }
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 4);
    return 1;
}
