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
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect4s;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19a5c;
} S8c970Glob;

extern void func_80047b74(void *, Rect4s *, s32, u32);
extern S8c970Glob D_800c76b0;
extern s32 D_8012f530;

void func_8008c970(u32 arg0, s32 arg1) {
    Rect4s rect;

    if (D_800c76b0.f19a5c & 0x8000) {
        rect.w = 40;
        rect.h = 30;
        rect.x = (arg0 % 3) * 40;
        rect.y = (arg0 / 3) * 30;
        func_80047b74(&D_8012f530, &rect, arg1, arg0);
    }
}
