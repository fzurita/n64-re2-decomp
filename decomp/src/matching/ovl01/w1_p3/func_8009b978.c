typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct { u8 pad[0x19A3C]; u32 f19a3c; } S_c76b0;
extern s32 func_800274f8();
extern s32 func_800275c0();
extern s32 func_8002767c();
extern s32 func_8004cd88();
extern void func_8004cdd4(void);
extern f32 func_80077adc();
extern s32 func_80085398();
extern s32 D_800ba424;
extern S_c76b0 D_800c76b0;
extern s32 D_800e1158;
extern s32 D_80132100;
extern s32 D_80132104;
extern s32 D_8013a430;
void func_8009b978(void) {
    do {
        if (func_8002767c(0) != 0) break;
        func_8004cd88(1);
    } while (1);
    func_800274f8(0x200, 0, 7, 1);
    func_800275c0(0, 0x7FFF, 0xFFFF, 0);
    if ((*(u16 *)((s8 *)(D_8013a430) + (0x244))) != 0) {
        func_80077adc(0x10000, &D_800e1158);
    }
    func_80085398(D_80132100, D_80132104, &D_800ba424);
    D_800c76b0.f19a3c &= 0xFDFFFFFF;
    func_8004cdd4();
}