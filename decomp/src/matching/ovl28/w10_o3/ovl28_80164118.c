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
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0xCA];
    s8 f2B6;
    u8 pad2B7[1];
    u16 f2B8;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl28_80164118(Work *arg0, s32 arg1, s32 arg2) {
    s32 ok;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x07000200;
        *((u8 *)arg0 + 6) = 1;
        arg0->f2B8 |= 0x20;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x10);
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f4 = 0x01010000;
            arg0->f2B6 = 40;
            if (!(func_80033604() & 1)) {
                arg0->f4 = 0x01080000;
            }
            ok = 0;
            if (!(func_80033604() & 1) && D_800c76b0.f19CEF == 0) {
                ok = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0;
            }
            if (ok != 0) {
                arg0->f4 = 0x01040200;
            }
        }
        func_80032b5c(arg0, 0);
        break;
    }
}
