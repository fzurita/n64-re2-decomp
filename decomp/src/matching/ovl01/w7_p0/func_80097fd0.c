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

extern s32 func_80043988(s32, void *, s32, s32);
extern void func_800478b8(void *, u16, u16);
extern u8 *D_800c52dc;
typedef struct { u8 pad0[0x204]; s32 f204; } S_800df6b0;
extern S_800df6b0 D_800df6b0;
void func_80097fd0(void) {
    u8 *p = D_800c52dc + 0x3BD48;
    S_800df6b0 *s = &D_800df6b0;
    s32 i = 5;
    s32 y = 0xF0;
    do {
        s32 j;
        s32 x;
        y -= 0x30;
        i--;
        j = 7;
        x = 0x150;
        do {
            x -= 0x30;
            j--;
            func_800478b8(p, x, y);
            s->f204 = func_80043988(s->f204, p, 0, 0);
            p += 0x14;
        } while (j != 0);
    } while (i != 0);
}
