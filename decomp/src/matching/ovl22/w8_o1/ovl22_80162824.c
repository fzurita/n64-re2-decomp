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

extern s32 func_80033604(void);
extern s32 func_80037780();

void ovl22_80162824(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s8 *arg5) {
    s32 temp_s6;

    temp_s6 = *(s32 *)((s8 *)arg0 + 0x234);
    while (arg1-- != 0) {
        s32 temp_s0 = temp_s6 + (*(s32 *)(arg5 + 8) * 0x178) + 0x38;
        s32 v = (arg2 << 0x18) | (arg3 << 0x10) | (arg4 + ((func_80033604() & 0xFF) * 2));
        func_80037780(v, (s16)(*(u16 *)((s8 *)arg0 + 0x66) + *(u16 *)(arg5 + 6)), temp_s0, arg5);
        arg5 += 0xC;
    }
}
