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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} ItemSlot;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x7DB8];
    ItemSlot items[256];
} GlobalC76B0;

typedef struct {
    u8 pad0[8];
    u8 f08;
} Global12BF98;

extern s32 func_800837ac(void *, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e8b58;
extern s32 D_8012bebc;
extern Global12BF98 D_8012bf98;

s32 func_8008cce4(s32 arg0) {
    if (D_8012bebc != 0) {
        return 1;
    }
    if (arg0 == 18 && func_800837ac(&D_800e8b58, 18) != 0) {
        D_800c76b0.f19A5C |= 0x800000;
    }
    if (arg0 == 15 && D_800c76b0.items[D_8012bf98.f08].f1 == 0xFF) {
        D_800c76b0.f19A5C |= 0x800000;
        return 1;
    }
    if (arg0 == 17 && D_800c76b0.items[D_8012bf98.f08].f1 == 0xFF) {
        D_800c76b0.f19A5C |= 0x800000;
        return 1;
    }
    if (D_8012bf98.f08 != 0x80) {
        if (func_800837ac(&D_800e8b58, arg0) != 0) {
            return 1;
        }
    }
    if (arg0 == 14) {
        if (D_8012bf98.f08 != 0x80) {
            if (D_800c76b0.items[D_8012bf98.f08].f1 >= 5) {
                return 1;
            }
        }
        return 0;
    }
    if (D_8012bf98.f08 != 0x80) {
        if (D_800c76b0.items[D_8012bf98.f08].f1 != 0) {
            return 1;
        }
    }
    return 0;
}
