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

extern void func_80032b5c(void *, s32);
extern s16 func_80032d14(s32, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[0x22];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[0xE];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
} Sub_18288;

typedef struct {
    u8 pad0[0x18288];
    Sub_18288 *f18288;
} S_800c76b0;

typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} Sub_1152cc;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
} Arg_74464;

extern S_800c76b0 D_800c76b0;
extern Sub_1152cc *D_801152cc;

s32 func_80074464(Arg_74464 *arg0) {
    if (!(D_800c76b0.f18288->f26F & 0x80)) {
        if (D_800c76b0.f18288->f1F0 & 2) {
            D_800c76b0.f18288->f1F0 &= ~2;
        } else {
            D_800c76b0.f18288->f26F |= 0x80;
            D_800c76b0.f18288->f1F2 -= arg0->f2;
            if (D_800c76b0.f18288->f1F2 < 0) {
                if (D_800c76b0.f18288->f4 != 3) {
                    D_800c76b0.f18288->f4 = 3;
                    D_800c76b0.f18288->f5 = 0;
                    D_800c76b0.f18288->f6 = 0;
                    D_800c76b0.f18288->f7 = 0;
                }
            } else {
                s32 ang;
                D_800c76b0.f18288->f4 = 2;
                D_800c76b0.f18288->f5 = arg0->f1;
                D_800c76b0.f18288->f6 = 0;
                D_800c76b0.f18288->f7 = 0;
                ang = func_80032d14(
                    (s16)(D_801152cc->f4 + (D_801152cc->f8 >> 1)),
                    (s16)(D_801152cc->f6 + (D_801152cc->fA >> 1)),
                    D_800c76b0.f18288->f2A,
                    D_800c76b0.f18288->f32
                );
                ang -= D_800c76b0.f18288->f66;
                D_800c76b0.f18288->f1E0 = 0xC8;
                func_80032b5c(D_800c76b0.f18288, ang);
                func_80052bd0(4, 0);
                func_80052c6c(0xA, 0x96, 0);
            }
        }
    }
    return 1;
}
