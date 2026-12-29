typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern u16 D_80139a50[];
void func_80042d60(u16 *arg0) {
    u16 *dst = D_80139a50;
    u16 *src = arg0;
    s32 i;
    for (i = 2; i != -1; i--) {
        u16 *d = dst;
        s32 j;
        u16 *s;
        for (j = 2, s = src; j != -1; j--) {
            *d++ = *s++;
        }
        dst += 3;
        src += 3;
    }
}