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

extern s32 func_8006a880();
s32 ovl17_80166d58(void *arg0, s16 arg1) {
    s32 temp_a2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2CC)));
    temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x2C4)));
    if (temp_v1 & 1) {
        arg1 -= 0x400;
        if ((s16) (arg1 + (temp_v1 << 0xA)) == 0x400) {
            return func_8006a880(2, temp_a2) + 0x9C4 > (*(s32 *)((s8 *)(arg0) + (0x28)));
        } else {
            return func_8006a880(0, temp_a2) - 0x9C4 < (*(s32 *)((s8 *)(arg0) + (0x28)));
        }
    } else {
        if (arg1 == 0x400) {
            return func_8006a880(3, temp_a2) - 0x9C4 < (*(s32 *)((s8 *)(arg0) + (0x30)));
        } else {
            return func_8006a880(1, temp_a2) + 0x9C4 > (*(s32 *)((s8 *)(arg0) + (0x30)));
        }
    }
}
