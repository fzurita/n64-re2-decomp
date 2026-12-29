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
    s8 f0;
    u8 pad1;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
} S_bfa4;

extern S_bfa4 *func_80052eec(void *);
extern u32 func_80052f10(void *);
extern s32 D_800e90f4;
extern S_bfa4 *D_8010bfa4;
extern s32 D_8010c124;

void func_80052d10(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800e90f4 = 1;
    if (func_80052f10(&D_8010c124) < 0x20U && arg0 != 0) {
        D_8010bfa4 = func_80052eec(&D_8010c124);
        D_8010bfa4->f0 = 1;
        D_8010bfa4->f4 = arg0;
        D_8010bfa4->f2 = arg3;
        D_8010bfa4->f8 = arg1 << 7;
        D_8010bfa4->f6 = ((arg2 - arg1) << 7) / arg0;
    }
}
