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
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0xF0];
    s32 f120;
    u8 pad124[4];
    s32 f128;
    u8 pad12C[0x12];
    s16 f13E;
    u8 pad140[0x62];
    s8 f1A2;
    u8 pad1A3[0x11];
    s16 f1B4;
    s16 f1B6;
} S_obj;

typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} S_col;

extern s32 func_80066ec8(S_obj *, s32, S_col *);
extern s32 func_80069c60(s32, s32, s32, S_col *);

s32 func_80069680(S_obj *arg0, s32 arg1, S_col *arg2) {
    s32 y;
    s32 f2c;

    func_80069c60(arg0->f120, arg0->f128, arg1, arg2);
    f2c = arg0->f2C;
    if (arg2->fA & 0x20) {
        if (arg0->f1B4 < arg2->f0 - arg1 || arg0->f1B4 > arg2->f0 + arg2->f4 + arg1) {
            return func_80066ec8(arg0, arg1, arg2);
        }
        if (arg0->f128 < arg2->f2 || arg0->f128 > arg2->f2 + arg2->f6) {
            arg0->f1A2 = (f2c - 900) / -1800;
            arg0->f2C = -((u8)arg0->f1A2 * 1800);
            return 1;
        }
    } else {
        if (arg0->f1B6 + arg0->f13E < arg2->f2 - arg1 || arg0->f1B6 + arg0->f13E > arg2->f2 + arg2->f6 + arg1) {
            return func_80066ec8(arg0, arg1, arg2);
        }
        if (arg0->f120 < arg2->f0 || arg0->f120 > arg2->f0 + arg2->f4) {
            arg0->f1A2 = (f2c - 900) / -1800;
            arg0->f2C = -((u8)arg0->f1A2 * 1800);
            return 1;
        }
    }
    y = func_80069c60(arg0->f120, arg0->f128, arg1, arg2) - ((arg2->fA >> 6) & 0x1F) * 1800;
    arg0->f2C = y;
    arg0->f1A2 = y / -1800;
    return 1;
}
