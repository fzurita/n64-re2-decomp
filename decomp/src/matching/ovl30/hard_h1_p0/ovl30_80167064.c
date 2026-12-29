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
extern s32 ovl30_801671cc();
extern s32 ovl30_8016721c();
void ovl30_80167064(s32 arg0, s32 arg1) {
    s16 temp_s1;
    s32 r;
    s32 temp_s0;

    if ((*(u8 *)((s8 *)(arg1) + (0x12))) == 0) {
        temp_s1 = (func_80033604() & 7) - 3;
        r = func_80033604() & 3;
        if ((((u32)r << 1) & 1U) != 0) {
            r = r + 1;
        }
        r &= 0xFF;
        temp_s0 = r;
        if (temp_s0 & 1) {
            ovl30_801671cc(temp_s1);
        }
        if (temp_s0 & 2) {
            ovl30_8016721c(temp_s1);
        }
        (*(u8 *)((s8 *)(arg1) + (0x12))) = (*(u8 *)((s8 *)(arg1) + (0x11))) * (func_80033604() & 7);
    } else {
        (*(u8 *)((s8 *)(arg1) + (0x12))) -= 1;
    }
}
