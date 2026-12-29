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
    u8 pad00[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
} GState;

typedef struct {
    u8 pad00[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0xC];
    u8 f14[0x1CC];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0x67];
    s8 f26E;
    u8 pad26F[0x1D];
    u32 f28C;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_80032dbc(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl19_80164698(Work *arg0, s32 arg1, s32 arg2) {
    if (arg0->f28C < 0x190U && (D_800c76b0.f19A7A & 6)) {
        *(s32 *)&arg0->f04 = 0x03010100;
        arg0->f26E = 0;
        arg0->f1E0 = 0;
        func_80037780(0x81FA0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        func_80037780(0x817D0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        func_80037780(0x817D0, (func_80033604() & 0xFF) * 0x10, arg0->f14, 0);
        arg0->f1E8 = ((func_80033604() & 7) << 16) + 0x09000000;
        arg0->f1F4 = 0;
        func_80052bd0(1, 0);
        func_80052c6c(5, 0x50, 0);
        return;
    }
    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0xF00;
        arg0->f06 = 1;
        arg0->f1F4 = 0;
    case 1:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x40);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        arg0->f1E0 -= arg0->f1F4 * 5;
        arg0->f1F4++;
        if (arg0->f1E0 < 0) {
            arg0->f06 = 2;
            arg0->f1F4 = (func_80033604() & 0x1F) + 0x3C;
            arg0->f206 = 0;
        }
        break;
    case 2:
        if (arg0->f28C < 0x9C4U) {
            arg0->f06 = 3;
            arg0->f1E8 = 0x0D000700;
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100);
            break;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (--arg0->f1F4 == -1) {
            *(s32 *)&arg0->f04 = 0x01010000;
            arg0->f1E0 = 0x50;
        }
        break;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(s32 *)&arg0->f04 = 0x01010000;
            arg0->f1E0 = 0x64;
            arg0->f1E4 = 0;
        } else {
            func_80032b5c(arg0, 0);
        }
        break;
    }
}
