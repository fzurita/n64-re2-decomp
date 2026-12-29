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

extern s32 func_800837ac(void *, s32);
typedef struct { u8 pad0[0x19A3C]; u32 f19A3C; } S_800c76b0;
typedef struct { u8 f0; u8 f1; u8 pad[6]; } Entry_ffa8;
extern S_800c76b0 D_800c76b0;
extern u8 D_800e8d78[];
extern u8 D_800fa69c[];
extern u16 D_800fab98[];
extern u8 D_800facb0[];
extern u16 D_800fb3f8[];
extern Entry_ffa8 D_8012ffa8[];
void *func_8004bad8(u8 arg0) {
    s32 flag = 0;
    if (arg0 < 100) {
        flag = D_8012ffa8[arg0].f1;
    }
    if (D_800c76b0.f19A3C & 0x40) {
        if (flag != 0 && func_800837ac(D_800e8d78, flag) != 0) {
            return &D_800facb0[D_800fb3f8[flag + 0x91]];
        }
        return &D_800facb0[D_800fb3f8[arg0]];
    }
    if (flag != 0 && func_800837ac(D_800e8d78, flag) != 0) {
        return &D_800fa69c[D_800fab98[flag + 0x91]];
    }
    return &D_800fa69c[D_800fab98[arg0]];
}
