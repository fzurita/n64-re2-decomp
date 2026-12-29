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
    u32 f04;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28[3];
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
} Obj58e18;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E2];
    u8 f1E9;
} Obj58e18_b;

typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
} GlobalC76B0;

extern void func_80032b5c(void *, s32);
extern void func_80033680(void *, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_800551e0(void);
extern void func_80077adc(u32, void *);
extern void func_80077f30(s32, s32, void *);
extern u32 func_80089d54(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s16 D_8010dca0[];

void func_80058e18(Obj58e18 *arg0, s32 arg1, s32 arg2) {
    u32 flags;

    switch (((Obj58e18_b *)arg0)->f06) {
    case 0:
        ((Obj58e18_b *)arg0)->f06 = 1;
        arg0->f1E8 = (D_8010dca0[arg0->f1ED] << 24) + 0x700;
    case 1:
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(1, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 4;
        }
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        if (arg0->f66 & 0x200) {
            arg0->f66 += (arg0->f66 >> 2) & 0xFF;
        } else {
            arg0->f66 -= (arg0->f66 >> 2) & 0xFF;
        }
        if (!(arg0->f66 & 0x3E0)) {
            arg0->f66 &= 0xFF00;
            ((Obj58e18_b *)arg0)->f06 = 2;
        }
        break;
    case 2:
        ((Obj58e18_b *)arg0)->f06 = 3;
        arg0->f1E8 = 0x07000700;
    case 3:
        ((Obj58e18_b *)arg0)->f06 += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 4:
        ((Obj58e18_b *)arg0)->f06 = 5;
        arg0->f1E8 = 0x08000700;
    case 5:
        if (((Obj58e18_b *)arg0)->f1E9 == 1) {
            func_80077adc(0x02040001, arg0->f28);
            func_80052bd0(2, 0);
            func_80052c6c(3, 150, 0);
            func_80052d10(20, 150, 0, 3);
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f08 == 15) {
            arg0->f1E0 = 5;
        }
        if (*arg0->f214 & 0x2000) {
            if (arg0->f08 != 15) {
                func_80033680(arg0, 1, 0);
            } else {
                func_80033680(arg0, 1, 1);
            }
        }
        arg0->f1E4 = 0;
        func_80032b5c(arg0, 0);
        break;
    case 6:
        ((Obj58e18_b *)arg0)->f06 += func_80089d54(arg0, arg1, arg2, 0x10200);
        break;
    case 7:
        func_800551e0();
        arg0->f04 = 0x01000000;
        break;
    }
}
