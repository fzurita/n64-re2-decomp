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
    u8 pad0[0xC];
    s16 fC;
    s16 fE;
    s16 f10;
    u16 f12;
    u8 pad14[0x2E];
    s16 f42;
    u8 pad44[6];
    s16 f4A;
} S_800ebb94;

extern u8 func_80033604(void);
extern S_800ebb94 *D_800ebb94;

void func_8003be38(void) {
    s16 tmp;
    if (D_800ebb94->f12 != 0) {
        if (D_800ebb94->fE < D_800ebb94->f4A) {
            D_800ebb94->fC = (s8)D_800ebb94->f42 * ((u8)(func_80033604() % 70) + 50);
            D_800ebb94->f10 = (s8)D_800ebb94->f42 * (u8)(func_80033604() % 50);
            tmp = (u8)(func_80033604() % 20) + 40;
            D_800ebb94->f12 = 0;
            D_800ebb94->fE = tmp;
            D_800ebb94->f4A = -(tmp * 3) / 10;
            D_800ebb94->f42 = (s8)((s8)D_800ebb94->f42 * -1);
        }
    } else if (D_800ebb94->fE <= 0) {
        D_800ebb94->f12 = 1;
    }
}
