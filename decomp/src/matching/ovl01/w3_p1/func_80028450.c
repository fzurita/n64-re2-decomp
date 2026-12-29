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
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    u8 pad18[0x64];
    s32 f7c[4];
    s32 f8c[4];
    s32 f9c[4];
    u8 padac[0x68];
    s32 f114;
    u8 pad118[0x5c];
    s32 f174;
} S28450;

extern s32 func_8002d188();
extern s32 func_8002fc00();
extern s32 func_80030d68();

void func_80028450(S28450 *arg0) {
    s32 temp_s0;
    s32 i;

    temp_s0 = arg0->f00;
    func_8002fc00(arg0, 0, 0x190);
    arg0->f0c = 1;
    arg0->f00 = temp_s0;
    func_80030d68(arg0);
    arg0->f08 = 0;
    arg0->f14 = 0;
    for (i = 3; i >= 0; i--) {
        arg0->f7c[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        arg0->f8c[i] = 0;
        arg0->f9c[i] = 0;
    }
    arg0->f114 = 0;
    arg0->f174 = 0;
    func_8002d188(arg0);
    arg0->f10 = 0xC8;
}
