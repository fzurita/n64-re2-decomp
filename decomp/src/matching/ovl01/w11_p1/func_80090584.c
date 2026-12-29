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
    u8 pad0[0x11];
    s8 f11;
    s8 f12;
} S_bf98;

typedef struct {
    u8 pad0[0x21944];
    u8 f21944[32];
    u8 pad21964[7];
    u8 f2196b;
} S_c76b0;

extern S_c76b0 D_800c76b0;
extern S_bf98 D_8012bf98;

void func_80090584(s32 arg0) {
    S_bf98 *bf = &D_8012bf98;
    s32 i = 8;
    s32 cnt = 0;
    s32 row8 = bf->f11 * 8;

    if (bf->f11 != 3) {
        do {
            i--;
            if (D_800c76b0.f21944[row8 + i] != 0xFF) {
                cnt++;
            }
        } while (i != 0);
        if (cnt != 0) {
            if (arg0 != 0) {
loop_dec:
                bf->f12--;
                if (bf->f12 < 0) {
                    bf->f12 = 7;
                }
                if (D_800c76b0.f21944[row8 + bf->f12] == 0xFF) {
                    goto loop_dec;
                }
            } else {
loop_inc:
                bf->f12++;
                if (bf->f12 >= 8) {
                    bf->f12 = 0;
                }
                if (D_800c76b0.f21944[row8 + bf->f12] == 0xFF) {
                    goto loop_inc;
                }
            }
        }
    } else {
        if (D_800c76b0.f2196b != 0xFF) {
            if (arg0 != 0) {
                bf->f12--;
                if (bf->f12 < 0) {
                    bf->f12 = D_800c76b0.f2196b - 1;
                }
            } else {
                bf->f12++;
                if (bf->f12 > D_800c76b0.f2196b - 1) {
                    bf->f12 = 0;
                }
            }
        }
    }
}
