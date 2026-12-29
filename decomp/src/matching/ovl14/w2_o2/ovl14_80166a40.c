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
    u32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[6];
    u8 fC;
    u8 padD[0x261];
    u8 f26E;
    u8 pad26F[0x46];
    s8 f2B5;
    u8 pad2B6[0xE];
    void *f2C4;
    u16 f2C8;
    u8 f2CA;
    u8 f2CB;
} Enemy33;
extern s32 ovl14_80166b0c();
extern s32 D_800e1130;
extern s32 ovl14_D_80168d14;
extern s32 ovl14_D_80168d60;
void ovl14_80166a40(Enemy33 *arg0, s32 arg1, s32 arg2) {
    if (arg0->f5 != 0xFF) {
        if (((u32)arg1 << 1) & 1U) {
            arg0->f5 = 0;
        }
        arg0->f2CB = arg0->f5;
        arg0->f2C4 = &D_800e1130;
        if (ovl14_D_80168d60 == arg0->fC) {
            ovl14_D_80168d60 = 0;
        }
        arg0->f2B5 = 2;
        arg0->f5 = 0xFF;
        ovl14_80166b0c(arg0);
        if (arg0->f26E != 0) {
            arg0->f0 &= ~0xE;
            arg0->f2C8 &= 0xFD0F;
        }
    }
    ((s32 (*)(Enemy33 *, s32, s32)) (&ovl14_D_80168d14)[arg0->f26E])(arg0, arg1, arg2);
}
