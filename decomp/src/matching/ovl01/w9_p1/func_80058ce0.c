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
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x184A];
    u32 f19A5C;
    u8 pad19A60[0x7A2E];
    u8 f2148E;
} S_800c76b0;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x21];
    s32 f28[3];
    u8 pad34[0x1B4];
    u8 f1E8;
    u8 f1E9;
    u8 f1EA;
} WorkObj;

extern f32 func_80048060(f32);
extern void func_80052df4(void);
extern void func_80077adc(s32, void *);
extern S_800c76b0 D_800c76b0;
extern s8 D_8010dc07;
extern s32 D_8010dd70;

void func_80058ce0(WorkObj *arg0, s32 arg1) {
    s32 val;

    if (D_800c76b0.f2148E < 2) {
        val = D_800c76b0.f18211;
    } else {
        s32 x = D_800c76b0.f18210;
        s32 xx = x * x;
        f32 f;
        val = D_800c76b0.f18211;
        f = (f32)(xx + val * val);
        D_8010dd70 = (s32)(f * func_80048060(f));
        val = D_8010dd70;
    }
    if ((!(arg1 & 0x10) && D_8010dc07 >= val) || !(D_800c76b0.f19A5C & 0x2000)) {
        if (arg0->f6 == 5) {
            arg0->f6 = 6;
            arg0->f1E8 = 7;
            arg0->f1E9 = 0;
            arg0->f1EA = 7;
            func_80077adc(0x02000001, arg0->f28);
            func_80052df4();
        }
    }
}
