typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x34];
    s32 f34;
    u32 f38;
    s32 f3c[2];
    s32 f44;
    s32 f48;
    u32 f4c;
    s32 f50;
} Sub;
typedef struct { s32 f0; s32 (*f4)(); } Vt;
typedef struct {
    u8 pad0[0x10C];
    s32 f10c;
    s32 f110;
    u8 pad114[0x54];
    Sub *f168;
    Vt *f16c;
    Vt *f170;
} Ctx;
extern s32 func_8002a7b4(Ctx *);
extern s32 func_8002a900(Ctx *);
void func_8002ab80(Ctx *arg0, s32 arg1, u32 *arg2, u32 arg3) {
    Sub *s0 = arg0->f168;
    if (s0->f34 == 0) {
        if (arg0->f16c->f4(arg0, s0->f3c[s0->f44]) == 0) {
            return;
        }
        s0->f34 = 1;
        s0->f50 += 1;
    }
    switch (s0->f48) {
    case 2:
        arg0->f170->f4(arg0, s0->f3c[s0->f44], &s0->f38, s0->f4c, arg1, arg2, arg3);
        if (s0->f38 < s0->f4c) {
            return;
        }
        s0->f48 = 0;
        if (*arg2 >= arg3) {
            return;
        }
    case 0:
        s0->f38 = 0;
        s0->f4c = arg0->f10c - 1;
        if (s0->f50 == arg0->f110) {
            func_8002a900(arg0);
        }
        s0->f48 = 1;
    case 1:
        arg0->f170->f4(arg0, s0->f3c[s0->f44], &s0->f38, s0->f4c, arg1, arg2, arg3);
        if (s0->f38 < s0->f4c) {
            return;
        }
        if (s0->f50 == 1) {
            func_8002a7b4(arg0);
        }
        s0->f34 = 0;
        s0->f44 ^= 1;
        s0->f38 = arg0->f10c + 1;
        s0->f4c = arg0->f10c + 2;
        s0->f48 = 2;
        break;
    }
}
