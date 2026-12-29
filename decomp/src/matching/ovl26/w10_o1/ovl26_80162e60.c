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
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0;

typedef struct {
    u8 pad0[2];
    s8 f2;
} SubWork;

typedef struct {
    u32 f0;
    u8 pad4[3];
    u8 f7;
    u8 pad8[0x128];
    u16 f130;
    u8 pad132[0xAE];
    u16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x57];
    SubWork sub;
    u8 pad2B7[0x16];
    u8 f2CD;
} Work;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl26_80162f98(void *);
extern S_800c76b0 D_800c76b0;

void ovl26_80162e60(Work *arg0, s32 arg1, s32 arg2) {
    SubWork *sub = &arg0->sub;

    if (arg0->f7 == 0) {
        arg0->f7 = 1;
        arg0->f25C |= 2;
        arg0->f1E8 = ((arg0->f2CD * 13 + 7) << 24) + 0x3F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x40);
        D_800c76b0.f19A78 &= 0xFFBF;
        arg0->f0 &= ~4;
        sub->f2 = 1;
    } else {
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            ovl26_80162f98(arg0);
            return;
        }
        func_80032b5c(arg0, 0);
    }
    arg0->f130 -= arg0->f1E0;
}
