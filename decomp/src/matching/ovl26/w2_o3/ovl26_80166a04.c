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

s32 ovl26_80166a04(void *arg0) {
    s16 temp_v1;

    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x1F2)));
    if ((temp_v1 <= (*(s16 *)((s8 *)(arg0) + (0x2C4)))) && (temp_v1 >= 0) && ((*(u8 *)((s8 *)(arg0) + (0x2B8))) == 0)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 7;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        return 1;
    }
    return 0;
}
