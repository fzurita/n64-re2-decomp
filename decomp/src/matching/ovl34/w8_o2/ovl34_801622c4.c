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
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl34_801622c4(Work *arg0, s32 arg1, s32 arg2) {
    switch (((u8 *)arg0)[6]) {
    case 0:
        ((u8 *)arg0)[6] = 1;
        arg0->f1E8 = (((u8 *)arg0)[5] << 24) + 0x300;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        if (((u8 *)arg0)[5] == 0) {
            func_80077adc(0x04000001, &arg0->f28);
        } else {
            func_80077adc(0x04010001, &arg0->f28);
        }
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04 = 0x01000000;
            arg0->f25C = 0;
            arg0->f26F &= ~0x80;
            D_800c76b0.f19A5C &= ~0x40;
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
