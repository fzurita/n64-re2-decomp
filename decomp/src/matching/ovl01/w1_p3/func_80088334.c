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
    s32 a;
    s32 b;
} S_80088334;

extern void func_800879a0(S_80088334 *);
extern S_80088334 D_8012a040[];

void func_80088334(s32 arg0) {
    D_8012a040[arg0].a = 4;
    D_8012a040[arg0].b = arg0;
    func_800879a0(&D_8012a040[arg0]);
}
