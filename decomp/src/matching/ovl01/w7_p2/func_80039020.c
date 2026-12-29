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
    s8 f00;
    u8 pad0[0x1C - 1];
    u8 f1c;
    u8 pad1[1];
    u8 f1e;
    u8 pad2[0x6C - 0x1F];
    s32 f6c;
    u8 pad3[0x7C - 0x70];
} S39020;

extern S39020 D_800ebda8[96];

s32 func_80039020(u8 arg0, u8 arg1, s8 arg2, s32 arg3) {
    u32 i = 0;

    if (arg3 != 0) {
        do {
            if (D_800ebda8[i].f1c == arg0 && D_800ebda8[i].f1e == arg1 && D_800ebda8[i].f6c == arg3) {
                D_800ebda8[i].f00 = arg2;
            }
            i++;
        } while (i < 96);
    } else {
        do {
            if (D_800ebda8[i].f1c == arg0 && D_800ebda8[i].f1e == arg1) {
                D_800ebda8[i].f00 = arg2;
            }
            i++;
        } while (i < 96);
    }
    return 0;
}
