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
    u32 flags;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 pad07[0x119];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0xC8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
} Obj69854;

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
    u16 f08;
    u16 f0A;
} Box69854;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GlobalC76B0;

extern s32 func_8006b220(Box69854 *);
extern s32 func_8006b264(Box69854 *);
extern GlobalC76B0 D_800c76b0;

s32 func_80069854(Obj69854 *arg0, s32 arg1, Box69854 *arg2) {
    u32 kind = arg2->f0A >> 4;
    s32 h;
    s32 steps;

    if (kind & 2) {
        { s32 t = arg2->x + 250; if ((u32)(arg0->f120 - t) > (u32)(arg2->w - 500)) return 0; }
        { s32 t = arg2->z - 650; if ((u32)(arg0->f128 - t) > (u32)(arg2->h + 1300)) return 0; }
    } else {
        { s32 t = arg2->z + 250; if ((u32)(arg0->f128 - t) > (u32)(arg2->h - 500)) return 0; }
        { s32 t = arg2->x - 650; if ((u32)(arg0->f120 - t) > (u32)(arg2->w + 1300)) return 0; }
    }
    h = func_8006b220(arg2) - func_8006b264(arg2);
    steps = h / -1800;
    arg0->f05 = 7;
    if (arg0->f04 == 4) {
        arg0->f05 = 26;
    }
    arg0->f1F6 = steps - 1;
    arg0->f06 = 0;
    arg0->f206 = 0;
    if (kind & 2) {
        if (arg0->f128 - arg2->z < (s32)(arg2->h >> 1)) {
            arg0->f1F4 = 0xC00;
            if (kind & 1) {
                arg0->f206 = 1;
            }
            arg0->f128 = arg2->z - arg1;
        } else {
            arg0->f1F4 = 0x400;
            if (!(kind & 1)) {
                arg0->f206 = 1;
            }
            arg0->f128 = arg2->z + arg2->h + arg1;
        }
    } else {
        if (arg0->f120 - arg2->x < (s32)(arg2->w >> 1)) {
            arg0->f1F4 = 0;
            if (kind & 1) {
                arg0->f206 = 1;
            }
            arg0->f120 = arg2->x - arg1;
        } else {
            arg0->f1F4 = 0x800;
            if (!(kind & 1)) {
                arg0->f206 = 1;
            }
            arg0->f120 = arg2->x + arg2->w + arg1;
        }
    }
    arg0->flags |= 8;
    D_800c76b0.f19A5C |= 0x40;
    return 1;
}
