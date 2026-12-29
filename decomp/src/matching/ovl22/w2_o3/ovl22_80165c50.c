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

extern s32 ovl22_D_80166894;
void ovl22_80165c50(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)()) (&ovl22_D_80166894)[(*(u8 *)((s8 *)(arg0) + (5)))])();
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}
