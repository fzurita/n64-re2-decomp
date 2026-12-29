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
extern s32 ovl35_801663a4();
extern s32 ovl35_D_8016684c;
void ovl35_80165c74(s32 arg0) {
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    if (temp_s0[0x18] != 0) {
        temp_s0[0x18]--;
        if ((temp_s0[9] & 1) && (temp_s0[0x18] & 1)) {
            ovl35_801663a4(arg0, 3, func_80033604() & 7);
        }
    }
    if (temp_s0[9] & 0x80) {
        ((s32 (*)(s32, void *)) (&ovl35_D_8016684c)[temp_s0[6]])(arg0, temp_s0);
    }
}
