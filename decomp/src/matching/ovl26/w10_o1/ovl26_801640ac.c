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
    u8 pad3[0xF];
    s8 f12;
    u8 f13;
    s8 f14;
} SubWork;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
    u8 pad2C9[4];
    u8 f2CD;
} Work;

extern u32 func_80033604(void);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl26_80166b98(void *, u8, s32);
extern S_800c76b0 D_800c76b0;

void ovl26_801640ac(Work *arg0, s32 arg1, s32 arg2) {
    SubWork *sub = &arg0->sub;

    if (*((u8 *)arg0 + 6) == 0) {
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E8 = ((arg0->f2CD * 13) << 24) + 0x3F00;
        arg0->f25C |= 2;
        sub->f12 = 1;
        sub->f13 = 0;
        sub->f14 = 8;
        D_800c76b0.f19A78 &= 0xFFBF;
        sub->f2 = 0;
    } else {
        if ((func_80033604() & 7) == 0) {
            ovl26_80166b98(arg0, (func_80033604() & 0xFF) % 3 + 11, 4);
        }
        if (sub->f13 != 0) {
            arg0->f4 = 0x01010000;
            arg0->f26F &= 0x7F;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x40);
}
