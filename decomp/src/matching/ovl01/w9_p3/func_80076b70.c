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
    u32 f_19a3c;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad3[5];
} S_119ee4;

extern void func_80078fc0(s32);
extern S_800c76b0 D_800c76b0;
extern s32 D_80119d84;
extern S_119ee4 D_80119ee4[3];

void func_80076b70(void) {
    if (!(D_800c76b0.f_19a3c & 0x2000)) {
        if (D_80119ee4[0].f1 != 0xFF) {
            if (D_80119ee4[0].f1 == 0) {
                if (D_80119ee4[0].f2 >= 0) {
                    if (D_80119d84 != 0) {
                        func_80078fc0(D_80119ee4[0].f2);
                    }
                    D_80119ee4[0].f0 = 1;
                }
            }
        }
        if (D_80119ee4[1].f1 != 0xFF) {
            if (D_80119ee4[1].f1 == 0) {
                if (D_80119ee4[1].f2 >= 0) {
                    if (D_80119d84 != 0) {
                        func_80078fc0(D_80119ee4[1].f2);
                    }
                    D_80119ee4[1].f0 = 1;
                }
            }
        }
        if (D_80119ee4[2].f1 != 0xFF) {
            if (D_80119ee4[2].f1 == 0) {
                if (D_80119ee4[2].f2 >= 0) {
                    if (D_80119d84 != 0) {
                        func_80078fc0(D_80119ee4[2].f2);
                    }
                    D_80119ee4[2].f0 = 1;
                }
            }
        }
    }
}
