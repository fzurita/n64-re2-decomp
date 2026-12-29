typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 f0;
    u8 pad4[4];
    s8 f8;
    s8 f9;
    u8 pada[2];
    s16 fc;
    s16 fe;
    u8 pad10[0x24];
    s16 f34;
    s16 f36;
    s16 f38;
} S_3d178;
extern s32 func_80038a20();
extern f32 func_80077adc();
extern s32 D_800e9028;
extern S_3d178 *D_800ebb94;
void func_8003d178(void) {
    s32 sp10[3];
    S_3d178 *p;
    sp10[0] = D_800ebb94->f34;
    sp10[1] = D_800ebb94->f36;
    sp10[2] = D_800ebb94->f38;
    func_80077adc(0x03060001, sp10);
    func_80038a20(0x030F1400, 0, &D_800e9028, &D_800ebb94->f34);
    p = D_800ebb94;
    p->f9 = 0;
    p->f8 = 0;
    D_800ebb94->fe = 0;
    D_800ebb94->fc = 0;
    D_800ebb94->f0 = 0;
}
