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
    s32 f4;
    s32 f8;
} DmaReq;

extern void func_80006d30(void *, void *, s32);
extern void func_80007320(s32, s32);
extern void func_8000c9e0(void *, s32, s32);
extern void func_80011390(void);
extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void func_800b4540(void);
extern void (*D_80143fd4)(void);
extern volatile u8 D_8015afc0;
extern volatile DmaReq D_8015afd0[4];
extern s32 D_8015b010;
extern s32 D_8015b028;

void func_800b467c(s32 arg0, s32 arg1, s32 arg2) {
    hwDisableIrq();
    if (D_80143fd4 == NULL) {
        func_80006d30(&D_8015b010, &D_8015b028, 1);
        D_8015afc0 = 0;
        D_80143fd4 = func_800b4540;
    }
    if (D_8015afc0 < 4U) {
        D_8015afd0[D_8015afc0].f0 = arg0;
        D_8015afd0[D_8015afc0].f4 = arg1;
        D_8015afd0[D_8015afc0].f8 = (arg2 + 0xF) & ~0xF;
        D_8015afc0++;
        func_80007320(arg0, arg2);
        hwEnableIrq();
        func_8000c9e0(&D_8015b010, 0, 1);
        func_80011390();
        return;
    }
    hwEnableIrq();
}
