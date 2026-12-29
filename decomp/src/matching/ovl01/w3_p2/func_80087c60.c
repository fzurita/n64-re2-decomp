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
    s32 f0;
    u32 f4;
} Sub87c60;

typedef struct {
    s32 f0;
    Sub87c60 *f4;
} Arg87c60;

extern void func_8000cec0(void *, void *, u64, u64, void *, void *);
extern void func_80087af0(void *);
extern u8 D_8012a034[];
extern s32 D_8013a230;
extern s32 D_8013a320;

void func_80087c60(Arg87c60 *arg0) {
    Sub87c60 *sub = arg0->f4;
    u8 *p = &D_8012a034[sub->f0];

    if (*p == 2) {
        u32 v;
        *p = 3;
        arg0->f0 = 8;
        v = sub->f4;
        if (v >= 0x65U) {
            func_8000cec0(&D_8013a320, arg0, v, 0, &D_8013a230, arg0);
            return;
        }
        func_80087af0(arg0);
    }
}
