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
    s32 f04;
    u8 pad08[0x1E8];
    u16 f1F0;
    u8 pad1F2[0x9A];
    u32 f28C;
} Work;

typedef struct {
    u8 pad00[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern s32 func_80033604(void);
extern GState D_800c76b0;

void ovl11_80162b5c(Work *arg0) {
    u32 dist;
    s32 r1;
    s16 r1_b;
    s32 r2;

    dist = arg0->f28C;
    r1 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400);
    r2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x320);
    r1_b = r1;
    if (dist < 0x1388U && (s16)r1 == 0 && (arg0->f1F0 & 0x800)) {
        arg0->f04 = 0x01010000;
    }
    if (dist < 0xBB8U && (s16)r2 != 0 && (D_800c76b0.f19A7A & 0x15) && (arg0->f1F0 & 0x800) && !(func_80033604() & 1)) {
        arg0->f04 = 0x010C0000;
    }
    if (dist < 0x7D0U && r1_b != 0 && (arg0->f1F0 & 0x800) && (D_800c76b0.f19A7A & 0x17) && (func_80033604() & 1)) {
        arg0->f04 = 0x010C0000;
    }
}
