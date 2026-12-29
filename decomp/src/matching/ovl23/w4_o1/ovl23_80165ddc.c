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
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1D9];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x55];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Ovl23Arg;

extern s32 func_80032ef4();
extern f32 func_80077adc();
extern s32 func_80089d54();
extern s32 ovl23_80163154();

void ovl23_80165ddc(Ovl23Arg *arg0) {
    s32 r;
    u16 temp_s2;

    temp_s2 = *(u16 *)((u8 *)(*(void **)((u8 *)arg0 + 0x250)) + 0x66);
    switch (arg0->f6) {
    case 0:
        func_80077adc(0x04020001, (u8 *)arg0 + 0x28);
        arg0->f1E8 = 0x06000300;
        arg0->f6 = 1;
        arg0->f1F6 = 0xA;
        arg0->f1E0 = 0x12C;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        arg0->f206 = 1;
    case 1:
        ovl23_80163154(arg0, (s16)temp_s2);
        arg0->f6 += func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        if (--arg0->f1F6 > 0) {
            arg0->f1E0 -= 0xF;
        } else {
            arg0->f1E0 -= 0x19;
        }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        arg0->f206 = 0;
        arg0->f26F = 0;
        arg0->f6 += 1;
    case 3:
        r = func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        r += func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        if (r != 0) {
            arg0->f1E8 = 0x06000300;
            arg0->f6 += 1;
        }
        break;
    case 4:
        if (func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x1A4), *(s32 *)((u8 *)arg0 + 0x218), 0x10400) != 0 ||
            func_80089d54(arg0, *(s32 *)((u8 *)arg0 + 0x1A4), *(s32 *)((u8 *)arg0 + 0x218), 0x10400) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= 0xED;
        }
        break;
    }
    if (arg0->f206 != 0) {
        func_80032ef4(arg0, (s16)temp_s2, 0x20);
    }
}
