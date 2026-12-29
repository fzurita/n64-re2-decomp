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
    u8 pad0[0x26A];
    u8 f26a;
} S35b84Arg;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19a5c;
    u8 pad1[0x215F8 - 0x19A60];
    s16 f215f8;
} S35b84Glob;

extern void func_80083758(void *, u32);
extern S35b84Glob D_800c76b0;
extern s32 D_800e8d08;
extern s32 D_800e8d28;

void func_80035b84(S35b84Arg *arg0) {
    if (D_800c76b0.f215f8 >= 3) {
        func_80083758(&D_800e8d28, arg0->f26a);
    } else if (D_800c76b0.f19a5c & 0x02000000) {
        func_80083758(&D_800e8d28, arg0->f26a);
    } else {
        func_80083758(&D_800e8d08, arg0->f26a);
    }
}
