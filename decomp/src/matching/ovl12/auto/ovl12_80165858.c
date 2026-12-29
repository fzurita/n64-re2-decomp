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

extern s32 func_80033604();
extern s32 ovl12_80164d5c();
extern s32 ovl12_80166980();
void ovl12_80165858(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;

    temp_a1 = func_80033604() & 0xF;
    (*(s32 *)((s8 *)(((temp_a1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234))))) + (0x60))) = 0x3F2F;
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 1;
    ovl12_80166980(arg0, temp_a1, 9);
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    ovl12_80164d5c(arg0, arg1, arg2);
}
