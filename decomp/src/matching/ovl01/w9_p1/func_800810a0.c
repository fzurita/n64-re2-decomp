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
} Arr6;

typedef struct {
    u8 f0;
    u8 f1;
} Pair2;

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9[0x1D7];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} WorkObj;

extern void func_8004e774(WorkObj *);
extern u8 func_80081d1c(WorkObj *, s32, s32);
extern u8 func_80081de8(WorkObj *, s32, s32);
extern void func_80083758(void *, u8);
extern Arr6 D_800b9cf0;
extern s32 D_800e8d00;
extern Pair2 D_8011b570[];

void func_800810a0(WorkObj *arg0) {
    Arr6 s = D_800b9cf0;
    s32 idx;

    switch (arg0->f6) {
    case 0:
        if (arg0->f8 < 16) {
            arg0->f1E0 = D_8011b570[arg0->f8 + 16].f0;
        } else {
            arg0->f1E0 = D_8011b570[arg0->f8 - 64].f0;
        }
        arg0->f1E4 = 0;
        {
            s32 v = s.a[0];
            arg0->f6 = 1;
            arg0->f1E8 = (v << 24) + 0x700;
        }
    case 1:
        if (func_80081d1c(arg0, arg0->f21C, arg0->f220)) {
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
                arg0->f5 = 4;
                arg0->f6 = 2;
            }
        }
        break;
    }
}
