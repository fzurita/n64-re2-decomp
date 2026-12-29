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
    u8 pad08[0x1E5];
    u8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[8];
    s16 f1FE;
    u8 pad200[0xB4];
    s16 f2B4;
    s16 f2B6;
    u16 f2B8;
    u16 f2BA;
} Obj7f770;

typedef struct {
    u8 pad0[6];
    u8 f06;
} Obj7f770_06;

typedef struct {
    u8 pad0[0x2195F];
    u8 f2195F;
} GlobalC76B0;

extern s32 func_80032e74(Obj7f770 *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_8011b54c;
extern u16 D_8011b560;

void func_8007f770(Obj7f770 *arg0) {
    s32 g1 = D_8011b54c;
    u32 g2 = D_8011b560;
    s32 res;

    res = func_80032e74(arg0, arg0->f2B4, arg0->f2B6, 0x400);
    if (((Obj7f770_06 *)arg0)->f06 == 0) {
        s32 ratio;
        arg0->f1ED = 0;
        ratio = (arg0->f1F2 << 12) / arg0->f1FE;
        if (D_800c76b0.f2195F & 1) {
            arg0->f1ED = 1;
        }
        if (ratio < 2000) {
            arg0->f1ED = 1;
        }
        if (ratio < 800) {
            arg0->f1ED = 2;
        }
    }
    if (arg0->f2B8 & 0x2000) {
        if (g1 != 0 && g2 < 6000) {
            arg0->f04 = 0x01010000;
        }
        if (arg0->f2BA < 3000) {
            if (((Obj7f770_06 *)arg0)->f06 == 5) {
                ((Obj7f770_06 *)arg0)->f06 = 6;
            }
            if (((Obj7f770_06 *)arg0)->f06 == 1) {
                ((Obj7f770_06 *)arg0)->f06 = 0;
                arg0->f2B8 &= ~0x2000;
            }
        }
        return;
    }
    if (arg0->f2BA < 8000) {
        if (arg0->f2BA > 1500) {
            {
                u32 cmd = 0x01010000;
                if (res != 0) {
                    cmd = 0x010C0000;
                }
                arg0->f04 = cmd;
            }
            return;
        }
        if (arg0->f2BA > 2000) {
            {
                u32 cmd = 0x01020000;
                if (res != 0) {
                    cmd = 0x010D0000;
                }
                arg0->f04 = cmd;
            }
            return;
        }
    } else {
        arg0->f2B8 |= 0x2000;
        arg0->f1F4 = 0;
        arg0->f2B8 &= ~0x1000;
    }
    if (arg0->f2BA < 200 && ((Obj7f770_06 *)arg0)->f06 < 2) {
        arg0->f04 = 0x01000200;
    }
    if (arg0->f2BA > 400 && ((Obj7f770_06 *)arg0)->f06 >= 2) {
        arg0->f04 = 0x01000000;
    }
}
