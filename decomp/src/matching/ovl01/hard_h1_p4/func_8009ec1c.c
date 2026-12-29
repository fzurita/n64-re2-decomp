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
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
} S9ec1c;

extern void func_8000f020(void);
extern void func_8006c044(void *, s32);
extern S9ec1c D_80134298;
extern s32 D_80134420;
extern s32 D_80134428;
extern s32 D_801344f4[1];

void func_8009ec1c(S9ec1c *arg0, s32 arg1) {
    D_80134298.f00 = arg0->f00 & 0x0FFFFFFF;
    D_801344f4[0] = 1;
    D_80134298.f04 = arg0->f04 & 0x0FFFFFFF;
    D_80134298.f08 = arg0->f08 & 0x0FFFFFFF;
    D_80134298.f0c = (arg1 + D_80134420) & 0x0FFFFFFF;
    func_8000f020();
    func_8006c044(&D_80134428, 0);
}
