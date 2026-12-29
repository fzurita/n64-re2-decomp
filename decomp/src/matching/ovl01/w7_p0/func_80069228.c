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
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; } Rect_69228;
typedef struct { u8 pad0[0x120]; s32 f120; } Obj_69228;
extern Rect_69228 D_80139e50;
void func_80069228(Obj_69228 *arg0, s32 arg1, Rect_69228 *arg2) {
    u32 code;
    u16 h = arg2->f6;
    code = ((u32)(arg0->f120 - (s16)((arg2->f4 + arg2->f0) - (h >> 1))) >> 30) & 2;
    code |= (u32)(arg0->f120 - (s16)(arg2->f0 + (h >> 1))) >> 31;
    switch (code) {
    case 0:
        D_80139e50.f4 = h;
        D_80139e50.f0 = arg2->f4 + arg2->f0 - arg2->f6;
        D_80139e50.f6 = arg2->f6;
        D_80139e50.f2 = arg2->f2;
        func_80069090(arg0, arg1, &D_80139e50);
        break;
    case 2:
        func_80066ec8(arg0, arg1, arg2);
        break;
    case 3:
        D_80139e50.f4 = h;
        D_80139e50.f0 = arg2->f0;
        D_80139e50.f6 = arg2->f6;
        D_80139e50.f2 = arg2->f2;
        func_80069090(arg0, arg1, &D_80139e50);
        break;
    }
}