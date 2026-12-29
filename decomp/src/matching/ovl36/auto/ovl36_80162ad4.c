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

void ovl36_80162ad4(void *arg0) {
    void *temp_v1;

    temp_v1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s8 *)((s8 *)(temp_v1) + (5))) = 5;
        (*(u16 *)((s8 *)(temp_v1) + (6))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x2A)));
        (*(u16 *)((s8 *)(temp_v1) + (8))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x32)));
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}
