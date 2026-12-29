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
    u8 pad0[0x21944];
    u8 f21944[24];
    u8 pad2195C[7];
    u8 f21963[8];
    u8 f2196B;
} S_800c76b0;

extern void func_8004cdd4(void);
extern S_800c76b0 D_800c76b0;

s32 func_8008c05c(s32 arg0) {
    u32 i = 0;

    if ((u32)(arg0 - 25) < 16U) {
        u8 idx;
        u8 mod;
        if (D_800c76b0.f2196B == 0xFF) {
            D_800c76b0.f2196B = 1;
        } else {
            D_800c76b0.f2196B++;
            if (D_800c76b0.f2196B >= 17) {
                func_8004cdd4();
                return 0;
            }
        }
        idx = (D_800c76b0.f2196B - 1) / 2;
        mod = (D_800c76b0.f2196B - 1) % 2;
        if (mod == 0) {
            D_800c76b0.f21963[idx] = (D_800c76b0.f21963[idx] & 0x0F) | ((arg0 - 25) << 4);
            return D_800c76b0.f2196B - 1;
        } else {
            D_800c76b0.f21963[idx] = (D_800c76b0.f21963[idx] & 0xF0) | (arg0 - 25);
            return D_800c76b0.f2196B - 1;
        }
    }

    for (; i < 24U; i++) {
        if (D_800c76b0.f21944[i] == 0xFF) {
            D_800c76b0.f21944[i] = arg0;
            return i;
        }
    }
}
