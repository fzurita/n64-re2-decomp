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

typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } Rect_69338;
typedef struct { s32 f0; } Obj_69338;

extern s32 func_800691c0(void *, s32, void *);
extern Rect_69338 D_80139e50;

s32 func_80069338(Obj_69338 *arg0, s32 arg1, Rect_69338 *arg2) {
    u32 code;
    u16 h = arg2->f6;
    code = ((u32)(arg0->f0 - (s16)((arg2->f4 + arg2->f0) - (h >> 1))) >> 30) & 2;
    code |= (u32)(arg0->f0 - (s16)(arg2->f0 + (h >> 1))) >> 31;
    switch (code) {
    case 0:
        D_80139e50.f4 = h;
        D_80139e50.f0 = arg2->f4 + arg2->f0 - arg2->f6;
        D_80139e50.f6 = arg2->f6;
        D_80139e50.f2 = arg2->f2;
        return func_800691c0(arg0, arg1, &D_80139e50);
    case 2:
        return 1;
    case 3:
        D_80139e50.f4 = h;
        D_80139e50.f0 = arg2->f0;
        D_80139e50.f6 = arg2->f6;
        D_80139e50.f2 = arg2->f2;
        return func_800691c0(arg0, arg1, &D_80139e50);
    }
}
