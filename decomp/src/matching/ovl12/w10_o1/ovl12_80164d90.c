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
    u8 pad[0x19AE6];
    u16 f19AE6;
} S_800c76b0;

typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[5];
    s8 f7;
    s8 f8;
    u8 pad9[2];
    u8 fB;
    u8 padC[9];
    u8 f15;
} SubWork;

typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    s16 f6;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x64];
    u8 f25C;
    u8 pad25D[0x57];
    SubWork sub;
} Work;

extern u32 func_80033604(void);
extern void func_80077d18(s32, void *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl12_80165388(void *, s32, s32);
extern void ovl12_80165a5c(void *, s32);
extern void ovl12_80166980(void *, s32, s32);
extern S_800c76b0 D_800c76b0;
extern u16 ovl12_D_80166e6c[];

void ovl12_80164d90(Work *arg0, s32 arg1, s32 arg2) {
    SubWork *sub = &arg0->sub;

    arg0->f1F4 = (D_800c76b0.f19AE6 & 0xFFF) - (arg0->f66 & 0xFFF);
    arg0->f1F4 += ovl12_D_80166e6c[func_80033604() & 7];
    arg0->f25C |= 2;
    arg0->f1AA &= 0xDFFF;
    if (arg0->f4 == 2) {
        func_80077d18(1, arg0);
    }
    if (sub->fB != 0 && sub->f15 == 0) {
        sub->fB |= 0x80;
        ovl12_80165388(arg0, arg1, arg2);
        return;
    }
    if (sub->f1 != 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 >>= 1;
    } else {
        arg0->f6 = 0x200;
        arg0->f1E0 = 0xF0;
        ovl12_80165a5c(arg0, 0);
    }
    sub->f8 = 0;
    arg0->f1E8 = 0x11000700;
    *((s8 *)arg0 + 0x2BF) = 1;
    arg0->f1F6 = 0x200;
    func_80089d54(arg0, arg1, arg2, 0x200);
    sub->f7 = 1;
    ovl12_80166980(arg0, 0, 0);
}
