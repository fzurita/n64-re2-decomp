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

extern s8 D_800f9ec0[];
extern u8 ovl04_D_801803f0[];
extern u16 ovl04_D_801806dc[];
extern u8 ovl04_D_80180980[];
u32 ovl04_8017b4c8(s32 arg0) {
    s32 sum;
    u32 i;
    u8 *p;

    sum = 0;
    p = ovl04_D_801803f0 + ovl04_D_801806dc[arg0];
    while (1) {
        if (*p >= 0xEEU) {
            for (i = 0; i < 6U; i++) {
                if (*p == ovl04_D_80180980[i]) {
                    if (i == 0) {
                        return (u32)(0x140 - sum) >> 1;
                    }
                    p++;
                    break;
                }
            }
            p++;
        } else {
            if (*p < 0x57U) {
                sum += D_800f9ec0[*p * 2 + 1];
            } else {
                sum += 0xE;
            }
            p++;
        }
    }
}
