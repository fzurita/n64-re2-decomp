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
    s16 f6;
    u8 pad8[10];
    s16 f12;
    u8 pad14[8];
    u8 f1C;
    u8 pad1D;
    u8 f1E;
    u8 pad1F[0x4D];
    s32 f6C;
    u8 pad70[0xC];
} Obj7C;

extern Obj7C D_800ebda8[0x60];

s32 func_80039184(u8 arg0, u8 arg1, s16 arg2, s16 arg3, s32 arg4) {
    u32 i;

    if (arg4 != 0) {
        for (i = 0; i < 0x60U; i++) {
            if (D_800ebda8[i].f1C == arg0 && D_800ebda8[i].f1E == arg1 && D_800ebda8[i].f6C == arg4) {
                D_800ebda8[i].f6 = arg2;
                D_800ebda8[i].f12 = arg3;
            }
        }
    } else {
        for (i = 0; i < 0x60U; i++) {
            if (D_800ebda8[i].f1C == arg0 && D_800ebda8[i].f1E == arg1) {
                D_800ebda8[i].f6 = arg2;
                D_800ebda8[i].f12 = arg3;
            }
        }
    }
    return 0;
}
