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

extern void func_80066ec8(void *, s32, void *);
extern void func_80069090(void *, s32, void *);
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } Rect_6944c;
typedef struct { u8 pad0[0x128]; s32 f128; } Obj_6944c;
extern Rect_6944c D_80139e50;

void func_8006944c(Obj_6944c *arg0, s32 arg1, Rect_6944c *arg2) {
    u32 code;
    u16 w = arg2->f4;
    code = ((u32)(arg0->f128 - (s16)((arg2->f6 + arg2->f2) - (w >> 1))) >> 30) & 2;
    code |= (u32)(arg0->f128 - (s16)(arg2->f2 + (w >> 1))) >> 31;
    switch (code) {
    case 0:
        D_80139e50.f6 = w;
        D_80139e50.f2 = arg2->f6 + arg2->f2 - arg2->f4;
        D_80139e50.f4 = arg2->f4;
        D_80139e50.f0 = arg2->f0;
        func_80069090(arg0, arg1, &D_80139e50);
        break;
    case 2:
        func_80066ec8(arg0, arg1, arg2);
        break;
    case 3:
        D_80139e50.f6 = w;
        D_80139e50.f2 = arg2->f2;
        D_80139e50.f4 = arg2->f4;
        D_80139e50.f0 = arg2->f0;
        func_80069090(arg0, arg1, &D_80139e50);
        break;
    }
}
