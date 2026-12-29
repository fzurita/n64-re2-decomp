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
    u8 b[8];
} Unaligned8;

typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
    u16 f6;
} RectLike;

extern u32 func_8006a75c(s32);
extern void func_8006aa50(s32, s32, s32, s32, s32, s32, s32 *, s32 *);
extern s32 func_8006b220(RectLike *);
extern s32 func_8006b264(RectLike *);
extern Unaligned8 D_800b9338;

void func_8006a8f4(s32 *arg0, RectLike *arg1, s32 arg2, s32 *arg3) {
    Unaligned8 local = D_800b9338;
    s32 x = arg1->f0;
    s32 y = func_8006b220(arg1);
    s32 z = arg1->f2;
    s32 w = arg1->f4;
    s32 h = func_8006b264(arg1) - y;
    s32 d = arg1->f6;

    switch (func_8006a75c(arg2)) {
    case 0:
        func_8006aa50(arg0[0], arg0[2], x, z, w, d, &arg3[0], &arg3[2]);
        break;
    case 1:
        func_8006aa50(arg0[1], arg0[2], y, z, h, d, &arg3[1], &arg3[2]);
        break;
    case 2:
        func_8006aa50(arg0[0], arg0[1], x, y, w, h, &arg3[0], &arg3[1]);
        break;
    }
}
