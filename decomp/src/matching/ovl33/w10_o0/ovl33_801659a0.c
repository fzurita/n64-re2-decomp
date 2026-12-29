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
    u32 f00;
    u32 f04;
    u8 pad08[0x5C];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[0x48];
    void *f234;
    u8 pad238[0x38];
    u16 f270;
    u8 pad272[0x42];
    u8 f2B4;
    s8 f2B5;
} Work;

typedef struct {
    u8 pad00[0x124];
    s16 f124;
} SubWork;

typedef struct {
    u8 pad00[0x19D38];
    u32 *f19D38[32];
} GState;

extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl33_801659a0(Work *arg0, s32 arg1, s32 arg2) {
    SubWork *sub = (SubWork *)arg0->f234;

    switch (((u8 *)arg0)[6]) {
    case 0:
        arg0->f1E8 = 0x0D000000;
        arg0->f68 = 0;
        arg0->f66 = 0;
        arg0->f64 = 0;
        arg0->f00 |= 2;
        *D_800c76b0.f19D38[arg0->f2B4 + 7] |= 2;
        sub->f124 = 0x1000;
        if (arg0->f270 & 1) {
            ((u8 *)arg0)[6] = 1;
        }
        break;
    case 1:
        ((u8 *)arg0)[6] += func_80089d54(arg0, arg1, arg2, 0x40);
        break;
    case 2:
        arg0->f04 = 0x01080000;
        arg0->f2B5 = 0;
        sub->f124 = 0;
        arg0->f00 &= ~2;
        *D_800c76b0.f19D38[arg0->f2B4 + 7] &= ~2;
        break;
    }
}
