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
    u8 pad1[0x20];
    s32 f_19a60;
    u8 pad2[0x750A];
    u8 f_20f6e;
    u8 pad3[0x309];
    s32 f_21278;
} S_800c76b0;

typedef struct {
    u8 pad0[0xD00C];
    u8 f_d00c;
} S_800fe288;

extern void func_8004ac04(s32, s32, s32, s32);
extern s32 func_8008c51c(s32);
extern S_800c76b0 D_800c76b0;
extern S_800fe288 D_800fe288;
extern u8 D_80131780;
extern s32 D_801317c4;

void func_80074110(void) {
    S_800c76b0 *g = &D_800c76b0;

    switch (g->f_20f6e) {
    case 0:
        if (func_8008c51c(0x1E) >= 0) {
            func_8004ac04(0, 0x100, 1, -0x01000000);
            g->f_20f6e = 1;
        } else {
            g->f_19a60 = D_801317c4;
            func_8004ac04(0, 0x100, 0, -0x01000000);
            g->f_21278 = 0;
            g->f_20f6e = 0;
        }
        break;
    case 1:
        if (!(D_800fe288.f_d00c & 0x80)) {
            if (!(D_800fe288.f_d00c & 1)) {
                D_80131780 = 1;
                g->f_19a3c |= 0x40000;
            } else {
                g->f_19a60 = D_801317c4;
            }
            g->f_21278 = 0;
            g->f_20f6e = 0;
        }
        break;
    }
}
