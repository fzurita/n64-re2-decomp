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
    s16 f04;
    u8 pad1[5];
    s8 f0b;
    u8 pad2[0x1C - 0xC];
    u8 f1c;
    u8 pad3[1];
    u8 f1e;
    u8 pad4[0x6C - 0x1F];
    s32 f6c;
    u8 pad5[0x7C - 0x70];
} S390e0;

extern S390e0 D_800ebda8[96];

s32 func_800390e0(u8 arg0, u8 arg1, s16 arg2, s8 arg3, s32 arg4) {
    u32 i = 0;

    if (arg4 != 0) {
        do {
            if (D_800ebda8[i].f1c == arg0 && D_800ebda8[i].f1e == arg1 && D_800ebda8[i].f6c == arg4) {
                D_800ebda8[i].f04 = arg2;
                D_800ebda8[i].f0b = arg3;
            }
            i++;
        } while (i < 96);
    } else {
        do {
            if (D_800ebda8[i].f1c == arg0 && D_800ebda8[i].f1e == arg1) {
                D_800ebda8[i].f04 = arg2;
                D_800ebda8[i].f0b = arg3;
            }
            i++;
        } while (i < 96);
    }
    return 0;
}
