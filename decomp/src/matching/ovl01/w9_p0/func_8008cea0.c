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
} InvSlot;

typedef struct {
    u8 pad0[0x21818];
    InvSlot f21818[16];
} GlobalC76B0;

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x23];
    s16 f2C;
} GlobalBF98;

extern s32 func_800837ac(void *, s32);
extern void func_8008c33c(u32, u32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e8b58;
extern GlobalBF98 D_8012bf98;

s32 func_8008cea0(s32 arg0, s32 arg1) {
    u32 idx = D_8012bf98.f08;
    u32 cur = D_800c76b0.f21818[idx].f1;

    if (func_800837ac(&D_800e8b58, arg0) != 0) {
        return 1;
    }
    if (cur != 0xFF) {
        if (arg0 == 15 || arg0 == 19 || arg0 == 18) {
            D_8012bf98.f2C++;
            if (D_8012bf98.f2C < 8) {
                return 1;
            }
            D_8012bf98.f2C = 0;
            if (cur == 0) {
                return 0;
            }
            cur--;
            func_8008c33c(idx, cur);
        }
        if (arg0 == 16) {
            D_8012bf98.f2C++;
            if (D_8012bf98.f2C < 8) {
                return 1;
            }
            D_8012bf98.f2C = 0;
            if (cur == 0) {
                return 0;
            }
            cur--;
            func_8008c33c(idx, cur);
        }
        if (arg0 == 14) {
            if (arg1 != 0) {
                cur -= 4;
            } else {
                cur--;
            }
            func_8008c33c(idx, cur);
            return 1;
        }
        if (cur == 0) {
            return 0;
        }
        func_8008c33c(idx, cur - 1);
    }
    return 1;
}
