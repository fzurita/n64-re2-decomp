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
    u8 pad[0x19A3C];
    s32 f19A3C;
} S_800c76b0;

typedef struct {
    u8 pad[0xE];
    s8 fE;
    s8 fF;
} S_800e9174;

extern s32 func_80026910();
extern s32 func_800274f8();
extern s32 func_800275c0();
extern s32 func_80027650();
extern s32 func_8002767c();
extern s32 func_8004cd88();
extern S_800c76b0 D_800c76b0;
extern S_800e9174 D_800e9174;
extern s32 ovl04_D_80181fac;

void ovl04_8017e248(s32 arg0) {
    func_80027650(3);
    func_800274f8(0x200, 0x1800, 7, 1);
    while (func_8002767c(0) == 0) {
        func_8004cd88(1);
    }
    func_80026910(ovl04_D_80181fac);
    func_800274f8(0x200, 0, 7, 1);
    func_800275c0(0, 0x7FFF, 0xFFFF, 0);
    func_8004cd88(1);
    if (arg0 == 0 && !(D_800c76b0.f19A3C & 0x200000)) {
        D_800e9174.fE = 2;
        D_800e9174.fF = 2;
    }
}
