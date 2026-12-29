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
    u8 pad08[0x1D8];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xC2];
    u16 f2B8;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern void func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl28_80163fe8(Work *arg0, s32 arg1, s32 arg2) {
    switch (((u8 *)arg0)[6]) {
    case 0:
        arg0->f1E8 = 0x01001F00;
        if (arg0->f2B8 & 1) {
            arg0->f1E8 = 0x0C001F00;
        }
        ((u8 *)arg0)[6] = 1;
        arg0->f1F4 = 60;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        func_800334c8(arg0, arg1, arg2, 1);
        if (((u8 *)arg0)[0x1EA] >= 21) {
            arg0->f1E0 >>= 1;
        }
        func_80089d54(arg0, arg1, arg2, 0x10080);
        func_80032b5c(arg0, 0);
        if (--arg0->f1F4 == -1) {
            arg0->f04 = 0x01010000;
        }
        break;
    }
}
