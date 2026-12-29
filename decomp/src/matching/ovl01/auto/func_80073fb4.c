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

extern s32 D_80115090;
s32 func_80073fb4(void *arg0) {
    s32 *temp_a2;
    u16 temp_a1;

    temp_a1 = (*(u16 *)((s8 *)(arg0) + (2)));
    temp_a2 = (&D_80115090)[(*(u16 *)(arg0))] + ((temp_a1 >> 3) & 0x1C);
    if ((*(u16 *)((s8 *)(arg0) + (4))) != 0) {
        *temp_a2 |= 0x80000000U >> (temp_a1 & 0x1F);
    } else {
        *temp_a2 &= ~(0x80000000U >> (temp_a1 & 0x1F));
    }
    return 0;
}
