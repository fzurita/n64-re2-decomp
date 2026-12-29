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
    u8 pad0[0x19A3C];
    s32 f19A3C;
} S_800c76b0;

typedef struct {
    s16 f0;
    s16 f2;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9[0x23];
} FadeSlot;

extern S_800c76b0 D_800c76b0;
extern FadeSlot D_800e9184[];

void func_800274f8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    FadeSlot *slot;
    u16 speed;

    speed = arg1; if (D_800c76b0.f19A3C & 0x02000000) speed = arg1 * 2;
    slot = &D_800e9184[arg0 & 0xFF];
    slot->f4 = (u32)arg0 >> 8;
    slot->f2 = speed;
    slot->f8 = arg3;
    if (arg2 & 4) {
        slot->f5 = 0xFF;
    } else {
        slot->f5 = 0;
    }
    if (arg2 & 2) {
        slot->f6 = 0xFF;
    } else {
        slot->f6 = 0;
    }
    if (arg2 & 1) {
        slot->f7 = 0xFF;
    } else {
        slot->f7 = 0;
    }
    if ((s16)speed < 0) {
        slot->f0 = speed + 0x8000;
    } else {
        slot->f0 = 0;
    }
}
