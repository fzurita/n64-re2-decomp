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
    s16 a[3];
} S16_3;

typedef struct {
    u8 a[3];
} U8_3;

typedef struct {
    u8 a;
    u8 b;
} PairU8;

typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 pad7;
    u8 f8;
    u8 pad9[0x1D7];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Obj811f4;

extern void func_8004e774(Obj811f4 *);
extern u8 func_80081d1c(Obj811f4 *, s32, s32);
extern u8 func_80081de8(Obj811f4 *, s32, s32);
extern void func_80083758(void *, u32);
extern S16_3 D_800b9cf0;
extern U8_3 D_800b9cf8;
extern s32 D_800e8d00;
extern PairU8 D_8011b670[];

void func_800811f4(Obj811f4 *arg0) {
    S16_3 sp10 = D_800b9cf0;
    U8_3 sp18 = D_800b9cf8;
    s32 state = arg0->f6;

    switch (state) {
    case 0:
        if (arg0->f8 < 0x10) {
            arg0->f1E0 = D_8011b670[arg0->f8 + 0x10].a;
        } else {
            arg0->f1E0 = D_8011b670[arg0->f8 - 0x40].a;
        }
        arg0->f1E4 = 0;
        arg0->f1E8 = (sp10.a[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        if (func_80081d1c(arg0, arg0->f21C, arg0->f220)) {
            arg0->f1E8 = (sp18.a[0] << 24) + 0x700;
            arg0->f6 = 2;
        }
        break;
    case 2:
        func_8004e774(arg0);
        if (func_80081de8(arg0, arg0->f21C, arg0->f220)) {
            func_80083758(&D_800e8d00, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 5;
                arg0->f6 = state;
            }
        }
        break;
    }
}
