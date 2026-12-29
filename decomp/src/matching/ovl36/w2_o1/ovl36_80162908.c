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

extern s32 func_80036ed8();
void ovl36_80162908(void *arg0) {
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    if (temp_s0[3] == 0) {
        temp_s0[2] = func_80036ed8(arg0, 0, 0x3B, 0);
        temp_s0[3] = 0xF;
    } else {
        temp_s0[3]--;
    }
}
