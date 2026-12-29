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

typedef struct GlobalStruct_D_8010bfa4 {
    u8 f_0x0;
    s8 f_0x1;
    u16 f_0x2;
    s16 f_0x4;
    u16 f_0x6;
    u16 f_0x8;
} GlobalStruct_D_8010bfa4;

extern GlobalStruct_D_8010bfa4 *func_80052eec(void *);
extern u32 func_80052f10(void *);
extern s32 D_800e90f4;
extern GlobalStruct_D_8010bfa4 *D_8010bfa4;
extern s32 D_8010c124;

void func_80052c6c(s32 arg0, s32 arg1, s32 arg2) {
    GlobalStruct_D_8010bfa4 *p;
    D_800e90f4 = 1;
    if ((func_80052f10(&D_8010c124) < 0x20U) && (arg0 != 0)) {
        D_8010bfa4 = func_80052eec(&D_8010c124);
        D_8010bfa4->f_0x0 = 1;
        p = D_8010bfa4;
        p->f_0x1 = arg1;
        p->f_0x4 = arg0;
        D_8010bfa4->f_0x2 = arg2;
        D_8010bfa4->f_0x6 = 0;
    }
}
