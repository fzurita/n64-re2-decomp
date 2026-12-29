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
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(Work *, s32, s32, s32);

void ovl30_80166a30(Work *arg0) {
    s32 s2 = arg0->f1A4;
    s32 s1 = arg0->f218;
    s32 a0;

    switch (((u8 *)arg0)[6]) {
    case 0:
        ((u8 *)arg0)[6] = 1;
        arg0->f1E0 = 600;
        a0 = ((u8 *)arg0)[5];
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f25C |= 1;
        arg0->f1E8 = ((a0 + 3) << 24) + 0xF00;
        if (a0 == 0) {
            arg0->f1F4 = 0x800;
        } else {
            arg0->f1F4 = 0;
        }
        func_80077adc((((a0 & 1) + 1) << 16) | 0x04000001, &arg0->f28);
    case 1:
        if (func_80089d54(arg0, s2, s1, 0x100) != 0) {
            arg0->f04 = 0x01000000;
            arg0->f25C &= ~1;
            arg0->f26F &= ~0x80;
        }
        func_80032b5c(arg0, arg0->f1F4 - arg0->rot_y);
        arg0->f1E0 -= 90;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    }
}
