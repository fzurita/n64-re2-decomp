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
    u8 pad7[0x21];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[8];
    s16 f200;
    u8 pad202[2];
    s16 f204;
    u8 pad206[0x56];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x86];
    u16 f19AE6;
} GlobalC76B0;

extern void func_80032ef4(void *, s32, s32);
extern void func_8003331c(void *, s32, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl32_801653c4(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x700;
        arg0->f6 = 1;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        func_80077adc(0x04010001, &arg0->f28);
    case 1:
        arg0->f28 += (arg0->f200 - arg0->f28) >> 1;
        arg0->f30 += (arg0->f204 - arg0->f30) >> 1;
        func_80032ef4(arg0, arg0->f1F6, 0x100);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*((u8 *)arg0 + 0x1E9) == 8) {
            arg0->f6 = 2;
            arg0->f66 = arg0->f1F6;
            func_80077adc(0x04010001, &arg0->f28);
        }
        break;
    case 2:
        D_800c76b0.f19AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.f19AE6 -= 0x800;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f6 = 3;
        }
        break;
    }
}
