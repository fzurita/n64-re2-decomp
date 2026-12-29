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

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
} Rect4;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} ObjA0;

extern s32 func_800691c0(ObjA0 *, s32, Rect4 *);
extern Rect4 D_80139e50;

s32 func_8006956c(ObjA0 *arg0, s32 arg1, Rect4 *arg2) {
    u32 code;

    code = ((u32)(arg0->f8 - (s16)(arg2->f6 + arg2->f2 - (arg2->f4 >> 1))) >> 30) & 2;
    code |= (u32)(arg0->f8 - (s16)(arg2->f2 + (arg2->f4 >> 1))) >> 31;

    switch (code) {
    case 0:
        D_80139e50.f6 = arg2->f4;
        D_80139e50.f2 = (arg2->f6 + arg2->f2) - arg2->f4;
        D_80139e50.f4 = arg2->f4;
        D_80139e50.f0 = arg2->f0;
        return func_800691c0(arg0, arg1, &D_80139e50);
    case 2:
        return 1;
    case 3:
        D_80139e50.f6 = arg2->f4;
        D_80139e50.f2 = arg2->f2;
        D_80139e50.f4 = arg2->f4;
        D_80139e50.f0 = arg2->f0;
        return func_800691c0(arg0, arg1, &D_80139e50);
    }
}
